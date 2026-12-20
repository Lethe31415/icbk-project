#include <opencv2/opencv.hpp>
#include <iostream>
using namespace cv;
using namespace std;
int main()
{ cout <<"OpenCV version:" << CV_VERSION << endl;
  Mat img=imread("3.jpg");
  if(img.empty()){
    cout <<"你的图呢?你个人机,请把图放到 ~/icbk目录下"<<endl;
    return -1;
  }
  Mat hsv;
  cvtColor(img,hsv,COLOR_BGR2HSV);
  Mat mask;
  inRange(hsv,Scalar(20,50,50),Scalar(85,255,220),mask);
  //扣出绿色：在hsv里把下限到上限范围内的像素变白，其余变黑
  vector<vector<Point>>contours;
  vector<Vec4i>hierarchy;
  findContours(mask,contours,hierarchy,RETR_EXTERNAL,CHAIN_APPROX_SIMPLE);
  //找出每个白块的位置
  for(size_t i=0;i<contours.size();i++)
  {double area=contourArea(contours[i]);//避免小噪点的干扰
   cout<<"轮廓"<<i<<"面积："<<area<<endl;
   if(area<500||area>5000){drawContours(mask,contours,i,Scalar(0),FILLED);}
   }
   Mat kernel=getStructuringElement(MORPH_ELLIPSE,Size(2,2));
   Mat eroded;
   erode(mask,eroded,kernel,Point(-1,-1),20);
   dilate(eroded,eroded,kernel,Point(-1,-1),2);
   findContours(eroded,contours,hierarchy,RETR_EXTERNAL,CHAIN_APPROX_SIMPLE);
   int count=0;
   for(size_t i=0;i<contours.size();i++){
    double area=contourArea(contours[i]);
    if(area<10)continue;
    double perimeter=arcLength(contours[i],true);
    double circularity =4*CV_PI*area / (perimeter*perimeter);
    if(circularity<0.5)continue;
    Rect box=boundingRect(contours[i]);
    box.x -=20;box.y -=15;box.width +=20;box.height +=20;
    rectangle(img,box,Scalar(0,0,255),2);
    count++;
   }
   cout<<"弹丸数量："<<count<<endl;
   putText(img,"count:"+ to_string(count),
           Point(20,50),FONT_HERSHEY_SIMPLEX,1,Scalar(255,0,0),2);
  Mat miniimg;
  resize(img,miniimg,Size(0,0),0.4,0.4);
  imshow("腐蚀前",mask);
  imshow("腐蚀后",eroded);
  imshow("结果",miniimg);
   //原图+框.因为上一次图片没展示全，现在缩小
  waitKey(0);
  destroyAllWindows();
  cout<<"收工!"<<endl;
   //等待按任意键，然后关闭窗口
  return 0;}