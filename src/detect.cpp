#include <opencv2/opencv.hpp>
#include <iostream>
using namespace cv;
using namespace std;
bool isDuplicate(const Rect& r, const vector<Rect>& boxes)
{
    for (const auto& b : boxes)
    {
        Rect inter = r & b;                              // 交集
        if (inter.area() == 0) continue;                 // 不相交，跳过
        double iou = inter.area()
                   / (double)(r.area() + b.area() - inter.area());
        if (iou > 0.3) return true;
    }
    return false;
}
int main()
{ cout <<"OpenCV version:" << CV_VERSION << endl;
  Mat img=imread("4.jpg");
  if(img.empty()){
    cout <<"你的图呢?你个人机,请把图放到 ~/icbk目录下"<<endl;
    return -1;
  }
  Mat hsv;
  cvtColor(img,hsv,COLOR_BGR2HSV);
  Mat mask;
  inRange(hsv,Scalar(30,50,128),Scalar(40,255,220),mask);
  vector<vector<Point>>contours;
  vector<Vec4i>hierarchy;
  findContours(mask,contours,hierarchy,RETR_EXTERNAL,CHAIN_APPROX_SIMPLE);
  for(size_t i=0;i<contours.size();i++)
  {double area=contourArea(contours[i]);
   cout<<"轮廓"<<i<<"面积："<<area<<endl;
   //if(area<500||area>5000){drawContours(mask,contours,i,Scalar(0),FILLED);}
   }
   Mat kernel=getStructuringElement(MORPH_ELLIPSE,Size(3,3));
   int count=0;
   vector<Rect>drawn_boxes;
   Mat eroded1;
   erode(mask,eroded1,kernel,Point(-1,-1),10);
   dilate(eroded1,eroded1,kernel,Point(-1,-1),8);
   findContours(eroded1,contours,hierarchy,RETR_EXTERNAL,CHAIN_APPROX_SIMPLE);
   for(size_t i=0;i<contours.size();i++){
    double area=contourArea(contours[i]);
    if(area<50)continue;
    double perimeter=arcLength(contours[i],true);
    double circularity =4*CV_PI*area / (perimeter*perimeter);
    if(circularity<0.8)continue;
    Rect box=boundingRect(contours[i]);
    box.x -=20;box.y -=15;box.width +=20;box.height +=20;
    if (isDuplicate(box, drawn_boxes)) continue;   // ★ 新增
        drawn_boxes.push_back(box);
    rectangle(img,box,Scalar(0,0,255),2);
    count++;}
   Mat eroded;
   erode(mask,eroded,kernel,Point(-1,-1),18);
   dilate(eroded,eroded,kernel,Point(-1,-1),8);
   findContours(eroded,contours,hierarchy,RETR_EXTERNAL,CHAIN_APPROX_SIMPLE);
   for(size_t i=0;i<contours.size();i++){
    double area=contourArea(contours[i]);
    if(area<50)continue;
    double perimeter=arcLength(contours[i],true);
    double circularity =4*CV_PI*area / (perimeter*perimeter);
    if(circularity<0.8)continue;
    Rect box=boundingRect(contours[i]);
    box.x -=20;box.y -=15;box.width +=20;box.height +=20;
    if (isDuplicate(box, drawn_boxes)) continue;   // ★ 新增
        drawn_boxes.push_back(box);
    rectangle(img,box,Scalar(0,0,255),2);
    count++;}
   Mat eroded2;
   erode(mask,eroded2,kernel,Point(-1,-1),15);
   dilate(eroded2,eroded2,kernel,Point(-1,-1),8);
   findContours(eroded2,contours,hierarchy,RETR_EXTERNAL,CHAIN_APPROX_SIMPLE);
   for(size_t i=0;i<contours.size();i++){
    double area=contourArea(contours[i]);
    if(area<50)continue;
    double perimeter=arcLength(contours[i],true);
    double circularity =4*CV_PI*area / (perimeter*perimeter);
    if(circularity<0.8)continue;
    Rect box=boundingRect(contours[i]);
    box.x -=20;box.y -=15;box.width +=20;box.height +=20;
    if (isDuplicate(box, drawn_boxes)) continue;   // ★ 新增
        drawn_boxes.push_back(box);
    rectangle(img,box,Scalar(0,0,255),2);
    count++; }
   cout<<"弹丸数量："<<count<<endl;
   putText(img,"count:"+ to_string(count),
           Point(20,50),FONT_HERSHEY_SIMPLEX,1,Scalar(255,0,0),2);
  Mat miniimg;
  resize(img,miniimg,Size(0,0),0.4,0.4);
  imshow("腐蚀前",mask);
  imshow("腐蚀后1",eroded1);
  imshow("腐蚀后2",eroded);
  imshow("腐蚀后3",eroded2);
  imshow("结果",miniimg);
  waitKey(0);
  destroyAllWindows();
  cout<<"收工!"<<endl;
   //等待按任意键，然后关闭窗口
  return 0;}