# UE DLSS5 Controller（实验性）

将第三方 UE 渲染插件暴露的 `r.DLSS5.*` 控制项集中到可拖入关卡的 `BP_DLSS5_Controller`，并提供 UE 原生后期处理参数。

本项目是控制层研究代码，不实现 DLSS 神经渲染，不是 NVIDIA 或 Epic 官方产品。没有安装兼容渲染插件时，DLSS 控制项不会产生效果。不存在的控制变量目前会被静默跳过；参数可见不代表底层支持。

## 安装

需要 Windows、UE 5.8、可编译 UE C++ 插件的 Visual Studio 工具链。遇到 `Could not find NetFxSDK install dir`，请通过 Visual Studio Installer 安装 .NET Framework SDK 和 Targeting Pack。

自行获取兼容的渲染依赖，例如 [DLSS5ForUE5](https://github.com/praveenkumarappu/DLSS5ForUE5)，并遵守其版本要求和许可证。官方 DLSS 相关依赖请从 [NVIDIA](https://developer.nvidia.com/rtx/dlss) 获取。这里不分发任何第三方 SDK、模型或 DLL。

保存并关闭 UE，运行以下命令，将示例路径换成自己的路径：

```powershell
powershell.exe -NoProfile -ExecutionPolicy Bypass -File .\BuildAndInstall.ps1 -EngineRoot "D:\UE_5.8" -ProjectFile "D:\MyProject\MyProject.uproject"
```

脚本编译插件后安装至项目 `Plugins/DLSSControl`，备份原插件和项目描述文件，启用控制插件及 Python 编辑器工具，生成 `Content/Plugins/DLSS5/BP_DLSS5_Controller`。原生插件必须随蓝图一起迁移；单独复制 `.uasset` 不够。

打开项目，将一个 Controller 拖入关卡，在 Details 修改参数。DLSS 默认关闭。移除 Actor 前先执行 `Disable DLSS5`。

## 参数

- DLSS：启用、Pass Count、Intensity、Scene Guides、Depth、Motion Vectors。
- 神经渲染提示：Preset、Style、Local Tone、Structure、Skin Structure、Automatic Character Mask、UI Correction。具体行为取决于底层插件，部分可能只是提示。
- UE 替代效果：Film Grain、Vignette、Color Saturation / Contrast / Gamma / Gain。它们不等同于 ReShade 的实现。

没有移植 CAS、Deband、DPX、LumaSharpen、Technicolor、SMAA、FakeHDR、UI Mask 或 ReShade 运动效果。没有实现 Global Tone、Upscaling WIP、Diffuse White 接口。

## 已知限制

- DLSS 控制变量是进程级全局状态，不随体积边界或权重混合。建议每个关卡只放一个控制器；多个世界或 Actor 会互相覆盖。
- 构造、编辑属性、BeginPlay 或手动 Apply 时应用；没有逐帧刷新或经过验证的 Sequencer 动画支持。
- 删除 Actor、结束 PIE 不会自动恢复此前控制变量。
- UE 原生后期效果才遵循后期体积规则。
- MRQ 图片序列输出、打包项目、不同显卡及多视口兼容性尚未验证。

## 验证记录

此前本地 UE 5.8.4 / Windows 环境完成过控制插件编译、蓝图生成及工程迁移。底层插件日志出现过成功推理记录；用户反馈启用深度和运动引导后边缘抖动消失。这些是单机观察，不是普遍质量保证，也不能证明 MRQ 输出有效。

公开版安装脚本已改为参数化；这次发布未重新进行 UE 编译和渲染测试。

## 许可

本仓库自编控制层代码采用 MIT 许可证。UE、NVIDIA、第三方插件及其资产的许可分别适用，不因本仓库开源而改变。
