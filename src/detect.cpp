#include <opencv2/opencv.hpp>
#include <iostream>
using namespace cv;
using namespace std;
int main()
{ cout <<"OpenCV version:" << CV_VERSION << endl;
   //打印opencv版本，确认环境配置成功
  Mat img = cv::imread("1.jpg");
   //先把图片1.jpg请进来,清不动就罢工
  if(img.empty()){
    cout <<"你的图呢?你个人机,请把1.jpg放到 ~/icbk目录下"<<endl;
    return -1;
  }//如果图片没读进来(打印错误并推出)
  Mat hsv;
  cvtColor(img,hsv,cv::COLOR_BGR2HSV);
  //BGR转HSV(换颜色坐标)，因为绿色在HSV里好框
  Mat mask;
  inRange(hsv,cv::Scalar(20,50,50),cv::Scalar(85,255,255),mask);
  //扣出绿色：在hsv里把下限到上限范围内的像素变白，其余变黑
  imshow("image",img);
  imshow("抠出来的绿色",mask);
   //打开两个窗口看看效果
  waitKey(0);
  destroyAllWindows();
  cout<<"收工!"<<endl;
   //等待按任意键，然后关闭窗口
  return 0;}