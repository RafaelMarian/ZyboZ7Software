# 2026-07-25T15:18:03.415933300
import vitis

client = vitis.create_client()
client.set_workspace(path="D:/VitisCode")

platform = client.create_platform_component(name = "zybo_video_platform",hw_design = "D:\XilinxZyboZ7_ImageRecognitionProject\XilinxZyboZ7_ImageRecognition\design_1_wrapper.xsa",os = "standalone",cpu = "ps7_cortexa9_0",domain_name = "standalone_ps7_cortexa9_0",compiler = "gcc")

platform = client.get_component(name="zybo_video_platform")
status = platform.build()

comp = client.create_app_component(name="pcam_i2c_test",platform = "$COMPONENT_LOCATION/../zybo_video_platform/export/zybo_video_platform/zybo_video_platform.xpfm",domain = "standalone_ps7_cortexa9_0")

status = platform.build()

comp = client.get_component(name="pcam_i2c_test")
comp.build()

status = platform.build()

comp.build()

