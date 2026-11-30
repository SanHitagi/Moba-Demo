# MOBA 原型 — UE 5.8 + GameplayAbilitySystem

一个以 **GAS（GameplayAbilitySystem）** 为核心、以 C++ 为核心，辅以蓝图开发的 MOBA 玩法原型。

- 引擎版本：**UE 5.8.4**
- 语言：**C++（框架层）+ Blueprint（内容层）**
- 玩法参考：英雄联盟
- 演示视频：[BV1xz1XzxEfA](https://www.bilibili.com/video/BV1xz1XzxEfA)

---

## 快速开始

### 运行打包版本

```
<发布包目录>/LOLDemo.exe
```

### 从源码运行

1. 安装 UE 5.8 与 任意 C++ 编辑器
2. 右键 `LOLDemo.uproject` → 用 C++ 编辑器打开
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
| **鼠标右键** | 移动 |
| **鼠标左键** | 移动和攻击 |
| **Q、W、E** | 技能 |

> 技能冷却、金币、装备状态均显示在 HUD 上。

---

## 已实现功能

### 战斗

- **普攻**：前摇 / 命中 / 后摇三段，前摇取消无伤害无冷却，后摇可被移动打断
- **四个技能**，覆盖 `Instant` 与 `Targeted` 两种施法形态
- **被动**：脱战 8 秒后持续回血，进入战斗自动暂停（`Ongoing Tag Requirements`）
- **伤害计算**（`ExecCalc`）：`基础伤害 + 攻击力×AD系数 + 法术强度×AP系数`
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
- **装备**：目录式 `ItemDataAsset`，用 `FName ItemId` 查找
- **购买 / 出售**：服务器权威，卖出返还 50%
- **装备效果重建**：清空所有装备 GE 后按当前持有重新应用

### UI

- HUD：血条、技能栏（含冷却）、金币
- 装备栏：6 格，蓝图布局，C++ 只负责填数据
- 商店：网格商品、图标即按钮、买不起自动变灰、金币变化实时刷新
- 属性面板： `AttributeSet` 中所有属性，新增属性自动出现

### 网络

- 移动复制（`CharacterMovementComponent` + 速度属性双端同步）
- 属性复制（`Health` / `MaxHealth` / `Mana` / 金币）
- 攻击目标同步（属性复制向下 + `Server` RPC 向上）
- 伤害飘字（服务器定向 `Client` RPC）
- 小兵死亡状态（复制布尔 + `OnRep` 驱动动画）

---

## 架构设计

### 1. 施法类型抽象：`CastType`

```
EAbilityCastType
├── Instant   按下按键立刻生效（加速、减伤）
└── Targeted  需要一个目标，先接近再施放（普攻、强化攻击、指向性技能）
```

一个技能可以拆成两个 GA，各自绑定不同的输入与施法类型。
PlayerController 只按 `CastType` 决定「立即释放」还是「记录待选目标」。

### 2. 用 GameplayTag 表达施法状态，而不是代码里的变量

Q 的「强化普攻窗口」是这样实现的：

```
GA_Garen_Q_Buff（Instant）
  ├── 应用 GE_Buff_SpeedUp      → 加速效果
  └── 应用 GE_Buff_WaitTarget    → 赋予 Tag: State.WaitTarget

GA_BasicAttack          ActivationBlockedTags  = State.WaitTarget
GA_Garen_Q_Damage       ActivationRequiredTags = State.WaitTarget
两个 GA 都绑定同一个 Input.Attack
```

按下左键时，PlayerController 只需按照 Tag 激活能力

```cpp
ASC->TryActivateAbilityByInputTag(Input.Attack, EAbilityCastType::Targeted);
```

具体激活普攻还是强化普攻，**由 GAS 的 Tag 互斥决定**。

### 3. 数据驱动

| 内容 | 承载方式 |
| --- | --- |
| 技能标识、输入、状态、伤害类型 | `GameplayTag`（`FDemoGameplayTags` 统一声明） |
| 伤害参数（AD/AP 系数、类型） | GA 上的 `DynamicAssetTags` + `SetByCaller` |
| 控制效果 | 一个通用 Debuff GE + 运行时 `SetDuration` + `DynamicGrantedTags` |
| 装备数据 | 一个目录式 `DataAsset`（`FName ItemId` 查找） |
| 属性列表 | 反射枚举 `AttributeSet` 中所有 `FGameplayAttributeData` |

### 4. 服务器权威的边界

| 必须在服务器 | 可以客户端预测 |
| --- | --- |
| 伤害结算、属性修改 | 移动 |
| 金币增减、装备购买 | 攻击动画 |
| 目标同步 | 技能前摇表现 |

客户端只做「请求」，状态由服务器复制回客户端。

---

## 未实现部分

- **角色模型为占位素材**，非自研，仅用于学习与演示（详见「素材说明」）
- **无音频**（攻击、命中、技能、脚步）
- **无受击特效**（闪白、击退、镜头震动）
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
└── Actor/          如 Minion Spawner
```

蓝图内容位于 `Content/Blueprint/`。

---

## 素材说明

本项目使用的角色模型、动画与贴图来自公开的第三方学习素材，**仅用于个人学习与作品演示，不用于商业用途**。

代码部分（C++ 与蓝图逻辑）为本人独立编写。

如果你要复用本项目代码，请自行替换为合规素材。
