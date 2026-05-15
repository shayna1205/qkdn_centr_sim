# qkdn_centr_sim

集中式 QKDN 按需密钥生成仿真工程。当前版本按抽象无向图实现：网络中只有一个中心控制器 `QKDNC` 和 37 个普通节点 `QkdnNode`，不再区分 QKD/QKR 层模块。

## 拓扑

拓扑数据来自两个外部文件：

- `D:/omnetppprojects/37nodes.xlsx`：节点编号、节点名称、纬度、经度。
- `D:/omnetppprojects/38edges.txt`：节点之间的无向连接关系。

仿真启动时，`QKDNC` 会读取这两个文件：

- 按 Excel 中的经纬度把 37 个节点布置在 Qtenv 画布上。
- 按 `38edges.txt` 建立无向图邻接表。
- NED 中的节点连线带宽固定为 `8kbps`。

## 模块

- `QKDNC`：中心控制器。负责生成用户任务、计算等价最短路径、选择路径、把路径拆成链路子任务并下发给对应发送节点，同时统计时延、缓存等待、缓存量和边使用次数。
- `QkdnNode`：普通节点。接收控制器下发的链路子任务；如果子任务可以立刻开始则进入 active 状态，否则进入 queued 状态，到预计开始时间再执行。

控制器下发方式是 `sendDirect()`，表示控制指令直接送达发送节点。因此 Qtenv 动画不会显示控制器到节点的物理连线动画，主要通过日志、边颜色和节点事件状态反映调度过程。

## 任务与并发

固定业务对当前配置为：

```ini
*.controller.fixedPairs = "1-21 1-14 1-10 1-25 1-35 1-22"
```

对应关系为：

- 北京1 -> 上海
- 北京1 -> 合肥1
- 北京1 -> 济南
- 北京1 -> 武汉
- 北京1 -> 广州
- 北京1 -> 成都

首轮任务从 `fixedFirstArrival` 开始，并用 `fixedInitialPairSpacing` 错开：

```ini
*.controller.fixedFirstArrival = 1s
*.controller.fixedInitialPairSpacing = 1s
```

因此首轮任务默认在 `1s, 2s, 3s, 4s, 5s, 6s` 依次生成。之后每个业务对独立按 `[30s,180s]` 的随机间隔继续生成：

```ini
*.controller.fixedInterArrivalMin = 30s
*.controller.fixedInterArrivalMax = 180s
```

节点做任务时仍然可以接收新任务。资源约束按“边”维护：同一条边上的子任务按该边可用时间排队，不同边上的子任务可以并发。

边队列由控制器显式记录并打印。每次子任务分配到边时，日志会显示该边当前队列，例如：

```text
[Edge 2 北京1(1)<->天津(6)] enqueue taskId=2 ..., queueDepth=3,
queue=[taskId=0(..., 1-11), taskId=1(..., 11-21), taskId=2(..., 21-31)]
```

## 路径算法

路径计算在 `src/QKDNC.cc` 中：

- `findAllShortestPaths(srcId, dstId)`：先用 BFS 求最短距离，再用 DFS 枚举所有等价最短路径。
- `choosePath(candidates, keyBytes)`：从等价最短路径中选择一条。

路径选择方式由 `pathSelection` 控制：

```ini
*.controller.pathSelection = "roundRobin"
```

可选值：

- `roundRobin`：对等价最短路径轮询分配。
- `busyAware`：按预计完成时间、队列长度、缓存量选择更空闲的路径。

路径为 `a-b-c-d` 时，控制器按链路子任务下发：

- `a-b` 下发给 `a`
- `b-c` 下发给 `b`
- `c-d` 下发给 `c`

## 关键参数

默认配置位于 `simulations/omnetpp.ini`。

```ini
sim-time-limit = 1000s
*.controller.trafficEndTime = 700s
*.bitRateBps = 8000bps
*.controller.fixedKeyBytes = 10000
```

说明：

- `sim-time-limit`：仿真总持续时间。
- `trafficEndTime`：停止生成新任务的时间。
- `bitRateBps`：链路密钥生成速率，当前为 `8000bps`。
- `fixedKeyBytes`：每个固定任务需要的密钥字节数，当前为 `10000`。

## 输出指标

结果文件输出到：

```ini
output-scalar-file = results/${configname}-${runnumber}.sca
output-vector-file = results/${configname}-${runnumber}.vec
```

常用 scalar 指标：

- `generatedTasks`：生成任务数。
- `completedTasks`：完成任务数。
- `droppedTasks`：无路由而丢弃的任务数。
- `avgTaskDelay`：平均任务完成时延。
- `maxTaskDelay`：最大任务完成时延。
- `avgCacheWait`：平均缓存等待时间。
- `maxCacheWait`：最大缓存等待时间。
- `maxControllerCacheBytesTotal`：控制器总缓存量峰值。
- `maxControllerCacheBytesOnSingleEdge`：单条边缓存量峰值。
- `edgeX.useCount`：第 X 条边使用次数。
- `edgeX.maxCacheBytes`：第 X 条边缓存量峰值。
- `node[i].maxActiveSubtasks`：节点 i 的最大并发子任务数。

常用 vector 指标：

- `taskDelay`
- `taskHopCount`
- `cacheWait`

## 日志

运行时控制器会在 Qtenv/Cmdenv 窗口打印任务生成和路径：

```text
[QKDNC] t=... generated taskId=..., selectedPath=...
[QKDNC]   dispatch taskId=..., predictedStart=..., predictedFinish=...
```

节点会打印子任务排队、开始、完成：

```text
[Node 1] t=... queued subtask taskId=...
[Node 1] t=... start subtask taskId=...
[Node 1] t=... finish subtask taskId=...
[Node 1] t=... report completion taskId=...
```

子任务完成后由发送节点主动向控制器上报。控制器收到 `LinkCompletion` 报告后，才会更新边队列、缓存统计和整条用户任务的完成状态：

```text
[QKDNC] t=... received completion report taskId=..., edge=...
```

## Qtenv 可视化

当前代码对边做了业务可视化：

- 边变红、变粗：这条边正在执行 QKD 子任务。
- 边恢复灰色：这条边当前没有 active 子任务。
- 边标签显示 `busy`：这条边正在执行任务。

注意：节点上的红点闪烁、节点外面的红方框是 Qtenv 自带的事件高亮，表示该模块刚收到消息或正在处理事件。它不是代码定义的业务状态，也不等于节点正在执行 QKD。判断 QKD 执行状态应优先看边是否标红，以及日志中的 `[Edge ...] active start / complete`。

## 运行

在 OMNeT++ shell 中进入工程目录后：

```powershell
opp_makemake -f --deep -O out -I.
make MODE=release
cd simulations
../qkdn_centr_sim.exe -u Qtenv -c RoundRobinFixed -n .. omnetpp.ini
```

也可以运行命令行版本：

```powershell
../qkdn_centr_sim.exe -u Cmdenv -c BusyAwareFixed -n .. omnetpp.ini
```

可用配置：

- `BusyAwareFixed`
- `RoundRobinFixed`
- `BusyAwareRandom`
- `RoundRobinRandom`
