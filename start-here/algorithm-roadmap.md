# 🗺️ 算法学习进阶表｜从初级到高级

[仓库首页](../README.md) · [入门指南](./README.md) · [按时间安排学习](./learning-path.md) · [算法思想总览](../algorithmic-thinking/)

这是一条覆盖计算机专业主要算法方向的建议路线。如果你是在校大学生、研究生或博士生，那么下面的这个进阶指南对你很适合。

**层层递进** 能独立完成并解释原因，就往下一层走。遇到困难，点击层级查看对应的算法和源码。第一次学习时选一门熟悉的语言即可。


## 一张表找到起点

| 层级 | 建议阶段 | 核心内容 | 自测任务 |
|---|---|---|---|
| [🌱 L1 编程与数学基础](#l1) | 本科入门 | 数值、位运算、循环与递归 | 手算并写出最大公约数的求解过程 |
| [🧱 L2 数据结构与基本操作](#l2) | 本科基础 | 数组、链表、栈、队列、哈希 | 用两种方法解两数之和，说明空间换时间的代价 |
| [🔎 L3 排序、查找与字符串](#l3) | 本科核心 | 分治、二分、排序、模式匹配 | 在重复元素中找到第一次出现的位置 |
| [🌳 L4 树、图与路径](#l4) | 本科核心 | 搜索树、堆、遍历、最短路 | 为带先修关系的课程排出学习顺序，发现循环依赖 |
| [🧩 L5 算法设计与证明](#l5) | 本科高阶 | 贪心、动态规划、回溯、分支限界 | 构造贪心失效的反例，再给出正确解法 |
| [🎲 L6 随机算法与高级分析](#l6) | 硕士基础 | 概率、均摊、随机化、复杂度 | 区分快排的最坏时间与期望时间 |
| [🌐 L7 图优化与大规模计算](#l7) | 硕士进阶 | 网络流、匹配、索引、流式计算 | 用一个割验证给定流是否已经最优 |
| [📐 L8 数值计算与机器学习](#l8) | 硕士专题 | 线性代数、优化、几何、统计学习 | 用两种方法拟合同一条直线，解释误差 |
| [🔬 L9 论文复现与实验](#l9) | 博士研究起步 | 研究问题、对照实验、复现 | 复现一项结论，报告在哪些数据上成立 |
| [🛰️ L10 前沿算法与独立研究](#l10) | 博士专题 | 计算模型、理论界限、算法设计 | 明确假设，提出可检验的改进并说明局限 |

**链接怎么读**　算法名称链接到仓库已有目录或源码。“拓展”列出建议继续学习的内容，部分尚无独立实现。硕博专题中的“起点”指可用于研究的基础材料，具体研究任务由读者完成。

## 本科 · 从写出程序到证明算法

<a id="l1"></a>

### 🌱 L1 编程与数学基础

先掌握变量、条件、循环和函数。可以从[什么是编程](./what-is-programming.md)、[语言选择](./recommand-learning-languages.md)和[环境搭建](./environment-setup.md)开始。

| 主题 | 算法与目录 | 练习重点 |
|---|---|---|
| 数值与进制 | [基础运算](../math/basic/) · [乘法表](../math/multiplication-table/) · [进制转换](../math/conversion/) · [数字与浮点比较](../math/number-theory/) | 区分整除、取余和近似相等 |
| 整数与计数 | [最大公约数](../math/gcd/) · [质数判定](../math/prime/) · [质因数分解](../math/factor/) · [快速幂](../math/power/) · [排列组合](../math/combination/) | 解释每轮循环如何缩小问题 |
| 递归 | [递归基础](../recursion/basic/) · [阶乘](../recursion/factorial/) · [斐波那契](../math/fibonacci/) · [汉诺塔](../recursion/hanoi/) · [尾递归](../recursion/tail-recursion/) | 画出调用栈，找出终止条件和重复计算 |
| 二进制 | [统计置位数](../bit-manipulation/count-bits/) · [判断 2 的幂](../bit-manipulation/power-of-two/) · [位反转](../bit-manipulation/reverse-bits/) · [只出现一次的数](../bit-manipulation/single-number/) | 用 8 位样例解释与、异或和移位 |
| 日历计算 | [闰年](../date-time/leap-year/) · [星期计算](../date-time/day-of-week/) · [日期差](../date-time/date-diff/) · [日历](../date-time/calendar/) | 用 1900 年和 2000 年检验世纪年规则 |

**过关练习**　用辗转相除法求 gcd(48, 18)，记录每一步的两个数。解释为什么换成余数后公约数集合不变，并检查 gcd(48, 0)。

<a id="l2"></a>

### 🧱 L2 数据结构与基本操作

先问程序最频繁的操作是什么，再选择数据结构。对每个选择比较访问、查找、插入、删除的时间和额外空间。

| 主题 | 算法与目录 | 练习重点 |
|---|---|---|
| 顺序存储 | [数组](../data-structures/array/) · [列表](../data-structures/list/) · [结构体](../data-structures/struct/) | 画出插入元素时需要移动的区间 |
| 双指针与原地操作 | [反转](../array/reverse/) · [旋转](../array/rotate/) · [移动零](../array/move-zeroes/) · [合并有序数组](../array/merge-sorted-array/) | 保持已处理区间的性质 |
| 链式存储 | [单链表](../data-structures/linked/singly/) · [双链表](../data-structures/linked/doubly/) · [循环链表](../data-structures/linked/circular/) · [双向循环链表](../data-structures/linked/doubly-circular/) | 处理空表、单节点和首尾删除 |
| 访问顺序 | [栈](../data-structures/stack/) · [队列](../data-structures/queue/) · [括号匹配](../problem-sets/easy/) | 比较后进先出和先进先出 |
| 快速查找 | [哈希表](../data-structures/hash/) · [映射](../data-structures/map/) · [集合](../data-structures/set/) · [去重](../array/unique/) · [两数之和](../array/two-sum/) | 区分平均查找代价与最坏代价 |
| 连续区间 | [最大子数组](../array/maximum-subarray/) · [三数之和与无重复最长子串](../problem-sets/medium/) | 判断何时移动指针、何时重置状态 |

**过关练习**　输入 [3, 3]，目标为 6。分别用双重循环和哈希表返回两个不同下标。解释为什么应先查找再插入。

**拓展**　前缀和、差分数组、滑动窗口、单调队列、快慢指针、跳表。

<a id="l3"></a>

### 🔎 L3 排序、查找与字符串

| 主题 | 算法与目录 | 练习重点 |
|---|---|---|
| 基本排序 | [冒泡](../sorting/bubblesort/) · [选择](../sorting/selectionsort/) · [插入](../sorting/insertsort/) · [希尔](../sorting/shellsort/) | 比较有序、逆序输入的比较和移动次数 |
| 高效比较排序 | [归并](../sorting/mergesort/) · [快速](../sorting/quicksort/) · [堆排序](../sorting/heapsort/) · [分治思想](../algorithmic-thinking/divide-and-conquer/) | 分析稳定性、递归深度和辅助空间 |
| 非比较排序 | [计数](../sorting/countingsort/) · [桶](../sorting/bucketsort/) · [基数](../sorting/radixsort/) | 说明值域、分布和位数对性能的影响 |
| 查找 | [线性查找](../searching/linear-search/) · [二分查找](../searching/binarysearch/) · [插值查找](../searching/interpolation-search/) · [哈希查找](../searching/hash-search/) · [查找对比](../searching/search-comparison/) | 判断预排序或建索引的成本是否值得 |
| 模式匹配 | [字符串基础](../string/basic/) · [朴素匹配](../string/nativesearch/) · [KMP](../string/KMPsearch/) · [Boyer–Moore 与 Rabin–Karp](../string/pattern-matching/) | 解释匹配失败后为什么可以跳过部分位置 |
| 压缩入门 | [游程编码 RLE](../compression/rle/) · [字符串压缩项目](../practice-projects/real-world/string-compression/) | 构造压缩后反而变长的输入 |

**过关练习**　在 [1, 2, 2, 2, 3] 中查找 2。任意匹配可返回下标 1、2 或 3，首次匹配只能返回 1。写出你维护的搜索区间，再试空数组和不存在的目标。

**拓展**　快速选择、外部归并排序、归并计数逆序对、Z 算法、Manacher、字典树、AC 自动机、后缀数组与后缀自动机。

<a id="l4"></a>

### 🌳 L4 树、图与路径

| 主题 | 算法与目录 | 练习重点 |
|---|---|---|
| 树的表示与遍历 | [二叉树](../tree/binarytree/) · [遍历](../tree/traversal/) · [树递归](../recursion/tree-recursion/) · [树搜索](../tree/tree-search/) | 对同一棵树写出前序、中序、后序与层序结果 |
| 有序索引 | [二叉搜索树](../tree/bst/) · [AVL 树](../tree/avl/) · [B+ 树](../tree/b+tree/) | 解释有序插入引起的退化以及旋转如何恢复平衡 |
| 优先队列 | [堆结构](../data-structures/heap/) · [堆操作](../tree/heap/) | 用大小为 k 的小顶堆维护最大的 k 个数 |
| 图的表示与遍历 | [图的表示](../graph/representation/) · [BFS](../graph/bfs/) · [DFS](../graph/dfs/) | 比较邻接表和邻接矩阵，避免重复访问 |
| 依赖与路径 | [拓扑排序](../graph/topological/) · [Dijkstra](../graph/dijkstra/) | 区分依赖顺序、最少边数和最小权重 |

**过关练习**　用边 A→B、A→C、B→D、C→D 表示四门课的先修要求。列出两种合法顺序。加入 D→A 后，解释为什么没有合法顺序。

**拓展**　并查集、Kruskal、Prim、Bellman–Ford、Floyd–Warshall、A*、强连通分量、桥与割点、最近公共祖先、红黑树、树状数组、线段树。

<a id="l5"></a>

### 🧩 L5 算法设计与证明

| 方法 | 算法与目录 | 证明或反例 |
|---|---|---|
| 分治 | [二分](../algorithmic-thinking/divide-and-conquer/binary-search/) · [归并](../algorithmic-thinking/divide-and-conquer/merge-sort/) · [快排](../algorithmic-thinking/divide-and-conquer/quick-sort/) | 写出递推式，说明子问题如何合成原问题的解 |
| 贪心 | [活动选择](../algorithmic-thinking/greedy-algorithm/activity-selection/) · [跳跃游戏](../algorithmic-thinking/greedy-algorithm/jump-game/) · [贪心找零](../algorithmic-thinking/greedy-algorithm/coin-change-greedy/) · [哈夫曼编码](../compression/huffman/) | 用交换论证说明局部选择何时安全 |
| 动态规划 | [记忆化](../recursion/dp-memoization/) · [背包](../algorithmic-thinking/dynamic-programming/knapsack/) · [换零钱](../algorithmic-thinking/dynamic-programming/coin-change/) · [最长递增子序列](../algorithmic-thinking/dynamic-programming/lis/) | 从状态含义推导转移、初值与遍历方向 |
| 序列与文本 | [最长公共子序列](../string/LCS/) · [编辑距离](../string/edit-distance/) · [正则匹配与单调栈练习](../problem-sets/hard/) | 解释子序列与连续子串的区别，尝试还原最优方案 |
| 回溯 | [排列](../algorithmic-thinking/backtracking/permutation/) · [组合](../algorithmic-thinking/backtracking/combination/) · [N 皇后](../algorithmic-thinking/backtracking/n-queens/) | 说明递归返回后要恢复哪些状态 |
| 分支限界 | [背包优化](../algorithmic-thinking/branch-and-bound/knapsack-optimization/) · [旅行商](../algorithmic-thinking/branch-and-bound/tsp/) · [装箱](../algorithmic-thinking/branch-and-bound/bin-packing/) · [任务分配](../algorithmic-thinking/branch-and-bound/task-assignment/) | 证明剪枝不会丢弃更优解 |

**过关练习**　面额为 1、3、4 的硬币各有无限枚，凑出 6。每次取最大可用面额会得到 4+1+1，最优解是 3+3。定义最少硬币数状态，再解释为什么这个反例足以否定贪心策略的普遍正确性。

**拓展**　区间 DP、树形 DP、状态压缩、数位 DP、博弈 DP、双向搜索、迭代加深、启发式剪枝。

## 硕士 · 从分析代价到选择模型

<a id="l6"></a>

### 🎲 L6 随机算法与高级分析

建议先掌握离散数学、概率、递推式和渐近记号。遇到“平均很快”时，先写明随机性来自输入分布还是算法自身。

| 主题 | 仓库起点 | 进阶问题 |
|---|---|---|
| 随机化 | [洗牌](../algorithmic-thinking/random-algorithm/shuffle/) · [随机抽样](../algorithmic-thinking/random-algorithm/random-sampling/) · [随机快排](../algorithmic-thinking/random-algorithm/randomized-quicksort/) | 怎样证明每个排列等可能？随机选基准会消除最坏情况吗？ |
| 正确性与概率 | [拉斯维加斯算法](../algorithmic-thinking/random-algorithm/las-vegas/) · [蒙特卡洛算法](../algorithmic-thinking/random-algorithm/monte-carlo/) · [估算 π](../math/monte-carlo/) | 区分运行时间的随机性、答案出错概率和估计误差 |
| 均摊分析 | [动态数组](../data-structures/array/) · [栈](../data-structures/stack/) · [哈希表](../data-structures/hash/) | 对倍增扩容的数组，推导连续 n 次追加的搬移总量 |
| 编码与信息 | [哈夫曼](../compression/huffman/) · [LZ77](../compression/lz77/) · [LZW](../compression/lzw/) | 比较频率编码与字典压缩的空间成本 |
| 复杂度与近似 | [旅行商](../algorithmic-thinking/branch-and-bound/tsp/) · [装箱](../algorithmic-thinking/branch-and-bound/bin-packing/) · [作业调度](../algorithmic-thinking/branch-and-bound/job-scheduling/) | 区分精确解、启发式解和有近似比保证的解 |

**过关练习**　对互异元素，分别推导快排每次选中最小元素和每次近似均分时的比较次数。再固定输入，改变随机种子，统计比较次数的均值与分布。解释为什么有限次实验不能证明最坏时间上界。

**拓展**　主定理、势能法、指示变量与期望、集中不等式、比较决策树下界、P 与 NP、归约与 NP 完全性、参数化算法、近似算法与在线竞争分析。

<a id="l7"></a>

### 🌐 L7 图优化与大规模计算

| 方向 | 仓库起点 | 进一步学习 |
|---|---|---|
| 网络流 | [最大流](../network-flow/max-flow/) · [Ford–Fulkerson](../network-flow/ford-fulkerson/) · [Edmonds–Karp](../network-flow/edmonds-karp/) · [最小割](../network-flow/min-cut/) | 残差网络、增广路径、最大流最小割定理。拓展到 Dinic、预流推进和最小费用流 |
| 匹配与分配 | [任务分配](../algorithmic-thinking/branch-and-bound/task-assignment/) · [网络流](../network-flow/) | 把二分图最大匹配建模为单位容量最大流。拓展到 Hopcroft–Karp、匈牙利算法 |
| 查询与索引 | [B+ 树](../tree/b+tree/) · [最大异或对](../bit-manipulation/max-xor-pair/) · [布隆过滤器](../practice-projects/real-world/bloom-filter/) | 比较范围查询、按位检索和可能误报的集合查询 |
| 海量数据 | [去重项目](../practice-projects/real-world/array-deduplication/) · [随机采样](../algorithmic-thinking/random-algorithm/random-sampling/) · [堆](../tree/heap/) | 拓展到外存排序、蓄水池采样、Count-Min Sketch、HyperLogLog 与流式 Top K |
| 系统算法 | [缓存](../practice-projects/real-world/cache-system/) · [限流](../practice-projects/real-world/rate-limiter/) · [一致性哈希](../practice-projects/real-world/consistent-hashing/) | 测量命中率、突发流量和节点变化后的迁移量。拓展到并行归并、工作窃取和分布式一致性 |

**过关练习**　设有向边 s→a、s→b、a→b、a→t、b→t 的容量分别为 3、2、1、2、3。找出流量为 5 的可行流，并给出容量为 5 的割。为什么二者相等足以说明最优？

**实现审查**　对照 [Edmonds–Karp 的说明](../network-flow/edmonds-karp/)和 [Python 源码](../network-flow/edmonds-karp/edmonds_karp.py)，分别计算残差矩阵的存储空间和 BFS 扫描一行的代价。再讨论稀疏图下换用邻接表的影响。

<a id="l8"></a>

### 📐 L8 数值计算与机器学习

本层与 L7 可以并行。先修线性代数、微积分和概率统计。机器学习相关链接中标为“阅读”的内容是学习材料。

| 方向 | 仓库起点 | 进一步学习 |
|---|---|---|
| 线性代数 | [矩阵乘法与余弦相似度](../math/linear-algebra/) · [高斯消元](../math/linear-algebra/gaussian.md) | 条件数、LU、QR、SVD、特征值迭代 |
| 数值方法 | [秦九韶算法](../math/polynomial/) · [牛顿迭代](../math/root-finding/) · [梯形法与辛普森法](../math/numerical-integration/) | 插值、收敛阶、舍入误差、共轭梯度法、常微分方程数值解 |
| 概率与统计 | [在线方差](../math/statistics/) · [最小二乘法](../math/statistics/least_squares.md) · [蒙特卡洛模拟](../math/monte-carlo/) | 协方差、最大似然、贝叶斯估计、MCMC、EM 算法 |
| 优化 | [梯度下降](../math/optimization/) · [背包优化](../algorithmic-thinking/branch-and-bound/knapsack-optimization/) | 凸优化、线性规划、对偶、内点法、随机梯度、动量法、Adam |
| 计算几何 | [单调链凸包](../math/geometry/) · [分治思想](../algorithmic-thinking/divide-and-conquer/) | 最近点对、扫描线、Voronoi 图、Delaunay 三角剖分、KD 树 |
| 统计学习 | [机器学习阅读](../resources/books/machine-learning-zhou-zhihua.md) · [统计学习方法阅读](../resources/books/statistical-learning-methods-li-hang.md) | K 近邻、朴素贝叶斯、逻辑回归、决策树、随机森林、提升法、SVM、K-Means、PCA |
| 深度学习与决策 | [深度学习阅读](../resources/books/deep-learning-goodfellow.md) · [Transformer 阅读](../resources/books/transformer-architecture.md) · [动态规划](../algorithmic-thinking/dynamic-programming/) | 反向传播、注意力、随机采样、价值迭代、Q 学习与策略梯度 |

**过关练习**　用 (0,1)、(1,3)、(2,4)、(3,8) 拟合直线。先用最小二乘公式求出斜率 2.2、截距 0.7，再用梯度下降复核。把横坐标放大十倍，记录相同学习率下的变化。区分参数误差、训练残差与停止条件。

## 博士 · 从复现结果到提出研究问题

<a id="l9"></a>

### 🔬 L9 论文复现与实验

先选一个可验证的问题。阅读原论文时写下算法假设、数据分布、对照方法与结论适用范围。下表提供起始代码和实验设计，具体论文与数据集按课题选择。

| 研究问题 | 起始目录 | 要控制或报告的变量 |
|---|---|---|
| 重复键占比怎样影响不同分区策略？ | [快排](../sorting/quicksort/) · [随机快排](../algorithmic-thinking/random-algorithm/randomized-quicksort/) | 固定输入规模和随机种子，改变重复率，统计比较次数、递归深度与峰值内存 |
| 同一种最大流算法为什么在稀疏图上表现不同？ | [图的表示](../graph/representation/) · [Edmonds–Karp](../network-flow/edmonds-karp/) | 保持图与源汇点不变，替换存储结构，比较扫描次数、运行时间与内存 |
| 过滤器的实测误报率与理论值是否一致？ | [布隆过滤器](../practice-projects/real-world/bloom-filter/) | 固定插入集合与未命中查询集，改变位数和哈希函数数目，报告误报率区间 |
| 特征尺度如何影响优化迭代？ | [梯度下降](../math/optimization/) · [最小二乘](../math/statistics/least_squares.md) | 控制样本、初始化与停止条件，比较缩放前后的损失曲线和迭代次数 |

**过关任务**　交付一份可复现报告，写明论文出处、复现目标、数据生成方法、代码版本、运行命令、机器环境、重复次数和误差范围。保留一次没有复现成功的结果，说明哪些原因已经排除，哪些仍需验证。

<a id="l10"></a>

### 🛰️ L10 前沿算法与独立研究

选择一个方向，明确问题规模、计算模型、正确性条件和资源预算。以下为可继续追踪的研究主题，链接提供基础算法或阅读入口。

| 方向 | 高阶算法与问题 | 从仓库哪里出发 |
|---|---|---|
| 理论计算机科学 | 随机化与去随机化、近似界限、细粒度复杂性、参数化复杂性、通信复杂性 | [随机算法](../algorithmic-thinking/random-algorithm/) · [算法设计阅读](../resources/books/algorithm-design.md) |
| 高级图算法 | 动态最短路、图稀疏化、谱图方法、近似最大流、次线性图算法 | [图算法](../graph/) · [网络流](../network-flow/) |
| 数据结构与检索 | 动态索引、简洁数据结构、局部敏感哈希、近似最近邻、HNSW | [树索引](../tree/) · [向量相似度](../math/linear-algebra/) · [字符串匹配](../string/pattern-matching/) |
| 并行与分布式算法 | 并行前缀和、分布式图计算、流式近似、缓存无关算法、通信代价 | [分治](../algorithmic-thinking/divide-and-conquer/) · [工程项目](../practice-projects/real-world/) |
| 科学计算 | 稀疏线性求解器、随机矩阵分解、自适应积分、多重网格、误差传播 | [矩阵运算](../math/linear-algebra/) · [数值积分](../math/numerical-integration/) |
| 学习与优化 | 非凸优化、分布式训练、在线学习、多臂老虎机、高效注意力、推理调度 | [优化](../math/optimization/) · [大模型阅读](../resources/books/llm-resources.md) · [Agent 阅读](../resources/books/ai-agent-resources.md) |

**过关任务**　把“算法更快”改写成可以被反驳的陈述。明确对照算法、输入族、正确率要求和计量方式。理论方向给出证明、边界条件或反例，实验方向给出可复现的对照结果、消融实验与失败案例。最后列出哪些结论仍然不能推出。

<a id="path"></a>

## 同一个问题怎样从本科走到博士？

**例题**　校园地图上，怎样从宿舍走到图书馆？每次只改变一个条件，观察原算法还能保证什么。

| 层次 | 条件变化 | 可以交付的结果 |
|---|---|---|
| 🌳 本科 | 每条路都算一步 | 用 [BFS](../graph/bfs/) 和前驱数组还原一条边数最少的路径 |
| 🧩 本科高阶 | 道路长度不同且非负 | 构造 BFS 选错的例子，用 [Dijkstra](../graph/dijkstra/) 求最短距离并解释正确性 |
| 🌐 硕士 | 地图规模和稠密度不断变化 | 对照[图的存储方式](../graph/representation/)与[堆](../tree/heap/)，推导成本并测量性能 |
| 🔬 博士起步 | 部分道路定期关闭 | 以每次重算为基线，复现一种动态最短路方法，核对更新后的距离 |
| 🛰️ 独立研究 | 更新频率与查询分布不同 | 提出可检验的假设，分析预处理、更新、查询与内存之间的取舍 |

**用 AI 自测**　先自己写出算法的适用条件，再让 AI 提出一个可能的反例。手算或运行代码核对，指出反例违反了哪个假设。最后换一个输入，验证修改后的方案。

[回到进阶总表](#一张表找到起点) · [基础练习](../problem-sets/easy/) · [进阶练习](../problem-sets/medium/) · [综合练习](../problem-sets/hard/) · [工程实践](../practice-projects/) · [参考书目](../resources/books/)
