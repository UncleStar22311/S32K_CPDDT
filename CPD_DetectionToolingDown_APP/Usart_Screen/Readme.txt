2020.09.28
功能描述：串口屏驱动函数调试
       1、实现CRC效验（可加可取消）
       2、完成串口中断接收
       3、发送屏幕文本显示成功，仅显示“合  格”和“不合格”
       
       全局变量：
       TouchscreenBeganDetectState   开始检测按钮屏幕状态值
       current_screen_id             当前ID值，在屏切换ID界面时反馈