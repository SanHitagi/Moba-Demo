# LoL 风格 MOBA 原型 — UE 5.8 + GameplayAbilitySystem

一个以 **GAS（GameplayAbilitySystem）** 为核心、以 C++ 为核心，辅以蓝图开发的 MOBA 玩法原型。

- 引擎版本：**UE 5.8.4**
- 语言：**C++（框架层）+ Blueprint（内容层）**
- 玩法参考：英雄联盟

---

## 快速开始

### 运行打包版本

```
<发布包目录>/LOLDemo.exe
```

### 从源码运行

1. 安装 **UE 5.8** 与 **Visual Studio 2022**（需「使用 C++ 的游戏开发」工作负载）
2. 右键 `LOLDemo.uproject` → `Generate Visual Studio project files`
3. 双击 `LOLDemo.uproject` 打开工程，等待编译完成
4. 打开地图 `Content/Blueprint/Maps/TestMap`
5. PIE 运行

### 联机测试

```
编辑器 → Play → Number of Players = 2 → Net Mode = Play As Listen Server
```

---

## 操作

| 输入 | 行为 |
| --- | --- |
| **鼠标左键点地面** | 移动 |
| **鼠标左键点敌人** | 追击并普攻（超出身位先接近） |
| **Q** | 加速 + 强化下一次普攻 |
| **W** | 减伤 |
| **E** | 范围持续伤害（旋风斩） |
| **右键点击装备栏中的装备** | 出售装备 |
| **点击装备栏的金币按钮** | 打开 / 关闭商店 |

> 技能冷却、金币、装备状态均显示在 HUD 上。

---

## 已实现功能

### 战斗

- **普攻**：前摇 / 命中 / 后摇三段，前摇取消无伤害无冷却，后摇可被移动打断
- **四个技能**，覆盖 `Instant` 与 `Targeted` 两种施法形态
- **被动**：脱战 8 秒后持续回血，进入战斗自动暂停（`Ongoing Tag Requirements`）
- **三段式伤害计算**（`ExecCalc`）：`基础伤害 + 攻击力×AD系数 + 法术强度×AP系数`
- **三种伤害类型**：物理 / 魔法 / 真实，分别对应护甲 / 魔抗 / 无视抗性
- **控制效果**：沉默、减速，用 `DynamicGrantedTags` 在运行时注入
- **伤害飘字**：服务器通过定向 `Client` RPC 发给对应玩家

### 兵线

- 近战兵 / 远程兵（远程兵使用投射物）
- 双方小兵从出生点出发，向敌方推进，在中线相遇
- AI：索敌最近的敌方单位，近战贴身、远程保持距离
- 小兵之间开启 RVO 避让，避免堆叠

### 经济

- **金币**：击杀归属判定（最后造成伤害者），金币存于 `PlayerState`
- **装备**：目录式 `DataAsset`（一个资产装全部装备），用 `FName ItemId` 查找
- **购买 / 出售**：服务器权威，卖出返还 70%
- **装备效果重建**：清空所有装备 GE 后按当前持有重新应用（简单换可靠）

### UI

- HUD：血条、技能栏（含冷却）、金币
- 装备栏：6 格，蓝图布局，C++ 只负责填数据
- 商店：网格商品、图标即按钮、买不起自动变灰、金币变化实时刷新
- 属性面板：**反射枚举** `AttributeSet` 中所有属性，新增属性自动出现

### 网络

- 移动复制（`CharacterMovementComponent` + 速度属性双端同步）
- 属性复制（`Health` / `MaxHealth` / `Mana` / 金币）
- 攻击目标同步（属性复制向下 + `Server` RPC 向上）
- 伤害飘字（服务器定向 `Client` RPC）
- 小兵死亡状态（复制布尔 + `OnRep` 驱动动画）

---

## 架构设计

### 1. 施法类型抽象：`CastType`

技能不是按「Q/W/E」区分的，而是按**时序特征**区分的：

```
EAbilityCastType
├── Instant   按下按键立刻生效（加速、减伤）
└── Targeted  需要一个目标，先接近再施放（普攻、强化攻击）
```

一个技能可以拆成两个 GA，各自绑定不同的输入与施法类型。
PlayerController **不知道任何具体技能的存在**，只按 `CastType` 决定「立即释放」还是「记录待选目标」。

**收益**：新增技能不需要修改 PlayerController。

### 2. 用 GameplayTag 表达施法状态，而不是代码里的变量

Q 的「强化普攻窗口」是这样实现的：

```
GA_Garen_Q_Buff（Instant）
  ├── 应用 GE_Q_SpeedUp      → 加速 2.5 秒
  └── 应用 GE_Q_Empowered    → 提供 Tag: State.Q.Empowered，持续 4.5 秒

GA_Attack          ActivationBlockedTags  = State.Q.Empowered
GA_Garen_Q_Attack  ActivationRequiredTags = State.Q.Empowered
两个 GA 都绑定同一个 Input.Attack
```

按下左键时，PlayerController 只做一件事：

```cpp
ASC->TryActivateAbilityByInputTag(Input.Attack, EAbilityCastType::Targeted);
```

具体激活普攻还是强化普攻，**由 GAS 的 Tag 互斥决定**。

**收益**：
- PlayerController 中没有任何技能分支判断
- 窗口时长、加速时长、冷却时长三者解耦（2.5s / 4.5s / 8s）
- 强化普攻释放后移除 GE 即「消耗窗口」，不需要额外状态

### 3. 数据驱动

| 内容 | 承载方式 |
| --- | --- |
| 技能标识、输入、状态、伤害类型 | `GameplayTag`（`FDemoGameplayTags` 统一声明） |
| 伤害参数（AD/AP 系数、类型） | GA 上的 `DynamicAssetTags` + `SetByCaller` |
| 控制效果 | 一个通用 Debuff GE + 运行时 `SetDuration` + `DynamicGrantedTags` |
| 装备数据 | 一个目录式 `DataAsset`（`FName ItemId` 查找） |
| 属性列表 | 反射枚举 `AttributeSet` 中所有 `FGameplayAttributeData` |

**收益**：加内容 = 配资产，而不是改代码。

### 4. 服务器权威的边界

| 必须在服务器 | 可以客户端预测 |
| --- | --- |
| 伤害结算、属性修改 | 移动 |
| 金币增减、装备购买 | 攻击动画 |
| 目标同步 | 技能前摇表现 |

客户端只做「请求」，状态由服务器复制回客户端。

---

## 技术要点与踩坑记录

以下是开发过程中真实遇到并解决的问题，按主题整理。

### GAS 相关

- **`AssetTags` ≠ `GrantedTags`**：`AssetTags` 只给 GE 分类，不会挂到 ASC 身上；能被 `HasMatchingGameplayTag` 查到的是 `ActivationOwnedTags` 与 `GrantedTags`。
- **`BlockAbilitiesWithTag` 对 Instant GA 无效**：它只在 GA 激活期间生效，Instant GA 立刻 `EndAbility`，Block 只持续一帧。要「持续一段时间的阻止」，必须用 GE 的 `GrantedTags` + 被阻止方的 `ActivationBlockedTags`。
- **两个 GA 共用同一个 Cooldown GE 会互相阻塞**：Instant 那个必须清空冷却配置。
- **`NonInstanced` GA 在 UE 5.3+ 会断言**：所有 GA 统一 `InstancedPerActor`。
- **`Input.*` 与 `Ability.*` 不能互相比较**：前者表示「玩家按了什么」，后者表示「这是个什么技能」，混用会让判断永远为假。
- **`AddLooseGameplayTag` 对未注册的 Tag 静默失败**。

### 属性相关

- **`FGameplayAttributeData` 与手动 `SetHealth()` 混用会算错**：GE 的 Modifier 记的是「我加了多少」，一旦属性被其他逻辑改过，回退就会偏差。最终方案是**只让 GE 改 `MaxHealth`，补血在重建函数里显式计算**。
- **`MaxHealth` 联动会误触发「进战斗」和「死亡」**：用 `bSuppressHealthSync` 标志在装备重建期间屏蔽。
- **属性变化委托订阅后必须「补查一次」**：委托只响应变化，不响应当前值。

### 网络相关

- **客户端属性是默认值**：`MaxWalkSpeed` 在客户端从未被设置过，导致移动修正刷屏（`LogNetPlayerMovement Verbose` 可见）。
- **`Client` RPC 只能发在有 player connection 的 actor 上**，玩家控制器最安全。
- **`PostGameplayEffectExecute` 只在服务器执行**，所以伤害飘字必须走 RPC。
- **`GetInstigator()` 对玩家技能返回 PlayerState**，取角色本体要用 `GetEffectCauser()` 或 `GetAvatarActor()`。

### 打包相关

**现象**：打包后启动崩溃

```
Missing global shader FSphericalDistortionCS's permutation 0
```

**排查路径**：

1. 从日志拿到 shader 名
2. 在 `Engine/Plugins` 中 grep 到它定义在 `CameraCalibrationCore` 插件（虚拟制片镜头标定，项目完全没用到）
3. 回看打包日志，发现 `module 'LOLDemo' depends on 'CameraCalibrationCore'`
4. 查 `Build.cs`，确认 `PrivateDependencyModuleNames` 里多了一项

**根因**：`Build.cs` 声明依赖 → 插件被启用 → 插件模块编进 `UnrealGame` 目标 → 插件的 global shader 被注册 → 但没有资产使用它，cook 不包含其 shader → 启动时 `VerifyGlobalShaders` 发现缺失。

**结论**：`Build.cs` 只加真正用到的模块。

---

## 已知限制

诚实列出未完成 / 不完善的部分：

- **角色模型为占位素材**，非自研，仅用于学习与演示（详见「素材说明」）
- **无音频**（攻击、命中、技能、脚步）
- **无受击特效**（闪白、击退、镜头震动）
- **无胜负判定**，无防御塔、无野怪
- **仅单兵线**
- **未做性能分析**：未使用 Unreal Insights 测量帧耗时，无对象池
- **无自动化测试**
- **AI 为手写状态判断**（追击 - 攻击），未使用行为树 / EQS
- **未实现装备合成与分类**
- **未实现经验与等级**
- **联机仅验证 2 人**，未测试更高人数与带宽

---

## 目录结构

```
Source/LOLDemo/
├── Character/      角色基类、玩家角色、小兵、投射物
├── GAS/            ASC、AttributeSet、GA 基类、ExecCalc、GameplayTags
├── Player/         PlayerController、PlayerState、EnhancedInputComponent
├── UI/             HUD、技能栏、装备栏、商店、属性面板（C++ 基类）
├── AI/             小兵 AI Controller
└── DemoGameMode / DemoHUD / MinionSpawner
```

蓝图内容位于 `Content/Blueprint/`。

---

## 素材说明

本项目使用的角色模型、动画与贴图来自公开的第三方学习素材，**仅用于个人学习与作品演示，不用于商业用途**。

代码部分（C++ 与蓝图逻辑）为本人独立编写。

如果你要复用本项目代码，请自行替换为合规素材。

---

## 待补充

<!-- 以下为需要你填写的内容 -->

- [ ] 演示视频链接
- [ ] 技术讲解视频链接（可选）
- [ ] 调试快捷键说明
- [ ] 项目截图 / GIF（放在 README 顶部效果最好）
