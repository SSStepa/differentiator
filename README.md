# Деревья выражений. Дифференциатор. Разложение в тейлора с Latex выводом и построением графиков через gnuplot
Этот проект является шестым заданием курса по программированию преподаваемого Ильёй Рудольфовичем Дединским(@ded32_ru) на первом курсе МФТИ ФРКТ.
Задание представляет из себя реализацию дифференциатора, основанного на бинарных деревьях.
Проект так же позволяет раскладывать функции в Тейлора и делает полноценный latex файл для вывода результата
![alt text](image-1.png)
# Возможности
- Считывает выражение в полной скобочной записи in-order читалкой
- Предоставляет выбор режима:
    - Вычислить выражения 
    - Взять n-ую производную
    - Разложить в ряд Тейлора
- Вывести результат работы в latex файл, скомпилировать и предоставить готовую pdf.
- построить график функции, полинома тейлора и касательной к заданной точке. График включается в latex

# Деревья выражений
>[!WARNING]
> Доступно использование переменных x, y, z. Можно использовать любую из них или несколько
> Использование переменных не из этого списка приведёт к ошибке выполнения и завершению программы

Читалка воспринимает все элементарные функции и работает с ними:
``` C
"+"    - ((5) + (x))
"*"    - ((5) * (x))
"-"    - ((5) - (x))   
"/"    - ((5) / (x)) 
"^"    - ((5) ^ (x))
"log"  - ((5) log (x))    // log_5(x)
"sin"  - (sin(x))
"cos"  - (cos(x))
"tan"  - (tan(x))
"cot"  - (cot(x))
"asin" - (asin(x))
"acos" - (acos(x))
"atan" - (atan(x))
"acot" - (acot(x))
"sh"   - (sh(x))
"ch"   - (ch(x))
"th"   - (th(x))
"cth"  - (cth(x))
"ash"  - (ash(x))
"ach"  - (ach(x))
"ath"  - (ath(x))
"acth" - (acth(x))
```

Выражения могут быть вложенными и тд. примеры:
```C
(sin((x) + (2)))

((sin(((15)*((x)^(3)))+(9)))+((cos(((15)*(x))-(7)))^(3)))

```

Вся информация храниться в форме бинарного дерева с узлами типа константа оператор или переменная
![alt text](b53fd911-3d30-4acd-b7a7-40f1451e2cd9.png)

Для подсчёта выражения вызывается функция `Calc` которая просто рекурсивно выполняет операции дерева и возвращает результат

Для подсчёта проверяется какие переменные есть и запрашивает у пользователя их значения.

# Дифференциатор 

Так же считывает дерево той же читалкой и начинает дифференцировать
Для этого функция рекурсивно идёт по дереву и формирует выходное дерево с узлами взятой производной.
Для реализации взятия n производной функция вызывается в цикле

## Tex
Любое действие сопровождается выводом умной фразы и информации о взятии производной. Например:
![alt text](image.png)

Результатом выполнения программы является latex файл с результатами работы в виде отчёта


# DSL

для выполнения дифференцирования был использован следующий DSL
``` C
// Операции входных узлов
#define IN_TYPE   ((inNode -> val).nodeType         )
#define IN_CONST  ((inNode -> val).nodeVal.constVal )
#define IN_VAR    ((inNode -> val).nodeVal.varVal   )
#define IN_OP     ((inNode -> val).nodeVal.opVal    )
#define IN_L      (inNode -> left )
#define IN_R      (inNode -> right)

// Операции выходных узлов
#define OUT_TYPE  (((*outNodePtr) -> val).nodeType         )
#define OUT_CONST (((*outNodePtr) -> val).nodeVal.constVal )
#define OUT_VAR   (((*outNodePtr) -> val).nodeVal.varVal   )
#define OUT_OP    (((*outNodePtr) -> val).nodeVal.opVal    )
#define OUT_L     ((*outNodePtr) -> left )
#define OUT_R     ((*outNodePtr) -> right)
#define OUT_LL    (((*outNodePtr) -> left ) -> left )
#define OUT_LR    (((*outNodePtr) -> left ) -> right)
#define OUT_RL    (((*outNodePtr) -> right) -> left )
#define OUT_RR    (((*outNodePtr) -> right) -> right)

// Операции получения значений узлов
#define L(ptr)   ((ptr) -> left)
#define R(ptr)   ((ptr) -> right)
#define T(ptr)   (((ptr) -> val).nodeType)
#define C(ptr)   (((ptr) -> val).nodeVal.constVal)
#define VAR(ptr) (((ptr) -> val).nodeVal.varVal)
#define OP(ptr)  (((ptr) -> val).nodeVal.opVal)

// создание константного узла
#define INIT_CONST(cVal)  binTreeNodeVal_t val = {};     \
                    val.nodeType         = CONST_T;      \
                    val.nodeVal.constVal = cVal;         \
                    RUN_COMMAND(TreeNodeCreate(val, outNodePtr), "PROBLEM WHILE CREATING CONST NODE");

// создание константного подузла
#define INIT_SUB_CONST(cVal, conPtr)                     \
                    val.nodeType         = CONST_T;      \
                    val.nodeVal.constVal = cVal;         \
                    RUN_COMMAND(TreeNodeCreate(val, &conPtr), "PROBLEM WHILE CREATING CONST NODE");

// создание операционного узла
#define INIT_OP(oVal)  binTreeNodeVal_t val = {};     \
                    val.nodeType         = OP_T;      \
                    val.nodeVal.opVal    = oVal;      \
                    RUN_COMMAND(TreeNodeCreate(val, outNodePtr), "PROBLEM WHILE CREATING OP NODE");

// создание операционного подузла
#define INIT_SUB_OP(oVal, conPtr)                                 \
                    val.nodeType         = OP_T;                  \
                    val.nodeVal.opVal    = oVal;                  \
                    RUN_COMMAND(TreeNodeCreate(val, &conPtr), "PROBLEM WHILE CREATING OP NODE");


// вызов функции взятия производной для левого(правого) сына
#define DIFF_L(conPtr)    RUN_COMMAND(Diff(IN_L, &conPtr, varToDiff, latexFile), "PROBLEM WHILE DIFF FIND");
#define DIFF_R(conPtr)    RUN_COMMAND(Diff(IN_R, &conPtr, varToDiff, latexFile), "PROBLEM WHILE DIFF FIND");

// вызов функции копирования дерева для левого(правого) сына или узла
#define COPY_NODE(conPtr)    RUN_COMMAND(CopyTreeNode(inNode, &conPtr), "PROBLEM WHILE COPYING LEFT SON TO NEW TREE");
#define COPY_L(conPtr)       RUN_COMMAND(CopyTreeNode(IN_L,   &conPtr), "PROBLEM WHILE COPYING LEFT SON TO NEW TREE");
#define COPY_R(conPtr)       RUN_COMMAND(CopyTreeNode(IN_R,   &conPtr), "PROBLEM WHILE COPYING LEFT SON TO NEW TREE");


// Убрать узел и заменить на
#define REPLACE_WITH(val)                  \
                TreeNodeDelete(node);      \
                INIT_SUB_CONST(val, *node);


// Проверка качеств узла 
#define IS_CONST(val) (val == CONST_T)
#define IS_VAR(val)   (val == VAR_T)
```

# Тейлор

Является апогеем всего что было до. Фактически объединяет последовательный вызов предыдущих функций.
Фактически создаётся массив из деревьев производных (они же коэффициенты разложения)
Затем этот массив вычисляется (каждый элемент переходит в число)
Далее просто выводится в Tex.

Тех в итоге состоит из взятия производных, результатов расчёта коэффициентов и затем вывода их с домножением на степени x.

Так же в Tex выводится график функции на котором есть функция, тейлор и касательная к введённой точке:
![alt text](0d7246d8-2711-44a8-83ec-5682e60bf9f2.png)

>[!NOTE]
> График стоится при помощи gnuplot. Точки считаются самостоятельно чтобы избежать разности синтаксисов
> Программа обозначает степень как ^ а gnuplot это **. 

Результат работы программы - теховый дамп с огромным количеством информации.
Например второй пример выше занимает около 104 страниц...

# Оптимизации

Простейшие оптимизации: свёртка констант и упрощение алгебры

При упрощении алгебры убираются узлы умножения на 1 и прибавления (вычитания) узла
Так же убираются узлы связанные с умножением на 0 и тд.

При свёртке констант убираются операции над константами. Логарифмы и тригонометрические функции остаются для удобства
(ну я думаю все согласятся что log_2(5) выглядит сильно лучше чем 2.32192809489)
До упрощения:
![alt text](logs/2026-12-03_15-55-30/dumpGraphviz2.png)
После упрощения:
![alt text](logs/2026-12-03_15-55-30/dumpGraphviz3.png)