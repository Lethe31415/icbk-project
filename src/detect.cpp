#include <opencv2/opencv.hpp>
#include <iostream>
using namespace cv;
using namespace std;
int main()
{ cout <<"OpenCV version:" << CV_VERSION << endl;
   //打印opencv版本，确认环境配置成功
  Mat img=imread("2.jpg");
   //先读取图片1.jpg
  if(img.empty()){
    cout <<"你的图呢?你个人机,请把2.jpg放到 ~/icbk目录下"<<endl;
    return -1;
  }//如果图片没读进来(打印错误并推出)
  Mat hsv;
  cvtColor(img,hsv,cv::COLOR_BGR2HSV);
  //BGR转HSV(换颜色坐标)，因为绿色在HSV里好框
  Mat mask;
  inRange(hsv,cv::Scalar(20,50,50),cv::Scalar(85,255,255),mask);
  //扣出绿色：在hsv里把下限到上限范围内的像素变白，其余变黑
  vector<vector<Point>>contours;
  vector<Vec4i>hierarchy;
  findContours(mask,contours,hierarchy,RETR_EXTERNAL,CHAIN_APPROX_SIMPLE);
  //找出每个白块的位置
  int count=0;
  for(size_t i=0;i<contours.size();i++)
  {double area=contourArea(contours[i]);//避免小噪点的干扰
   cout<<"轮廓"<<i<<"面积："<<area<<endl;
   if(area<1000||area>5000)continue;
   Rect box=boundingRect(contours[i]);
   rectangle(img,box,Scalar(0,0,255),2);
   count++;
   if(area>10000)//因为我发现两个挨着的弹丸会一起被一个框框住，所以我这样做是为了保证计算正确
   count++;}
   putText(img,"count:"+ to_string(count),
           Point(20,50),FONT_HERSHEY_SIMPLEX,1,Scalar(255,0,0),2);
   //标出数量
  Mat miniimg;
  resize(img,miniimg,Size(0,0),0.4,0.4);
  imshow("结果",miniimg);
   //原图+框.因为上一次图片没展示全，现在缩小
  waitKey(0);
  destroyAllWindows();
  cout<<"收工!"<<endl;
   //等待按任意键，然后关闭窗口
  return 0;}