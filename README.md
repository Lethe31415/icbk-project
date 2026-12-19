#ICBK校内赛 -零散小弹丸识别
##任务要求
准确识别绿色小弹丸数量，框出识别小弹丸。
##环境依赖
-Ubuntu 22.04
-Cmake 3.10以上
-opencv 4.5.4
-g++ 11.4
## 编译方法
mkdir build && cd build
cmake ..
make
##运行方法
cd ~/icbk
./build/detect
##已实现功能
-图片读取与显示
-HSV 绿色区域提取
- 算出每个轮廓的面积 剔除小噪点 框出弹丸 并计数
- 因为图片未展示完全，故缩小。
