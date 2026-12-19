#include <opencv2/opencv.hpp>
#include <iostream>
int main()
{ std::cout <<"OpenCV version:" << CV_VERSION << std::endl;
   //打印opencv版本，确认环境配置成功
  cv::Mat img = cv::imread("1.jpg");
   //读入图片1.jpg
  if(img.empty()){
    std::cout <<"图片读取失败。请把1.jpg放到 ~/icbk目录下"<<std::endl;
    return -1;
  }
   //如果图片没读进来(打印错误并推出)
  cv::imshow("image",img);
   //弹窗显示图片
  cv::waitKey(0);
  cv::destroyAllWindows();
   //等待按任意键，然后关闭窗口
  return 0;}