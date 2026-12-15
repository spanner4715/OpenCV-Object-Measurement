#include <opencv2/core/core.hpp>
#include <opencv2/highgui/highgui.hpp>
#include <opencv2/imgproc.hpp>
#include <iostream>
#include <algorithm>
#include <cstdio>
#include <opencv2/imgcodecs.hpp>
#include <iomanip>
#include <cmath>

using namespace cv;
using namespace std;
# define VISION_PI           3.14159265358979323846

float distanceCalculate(float x1, float y1, float x2, float y2);
void on_mouse(int event, int x, int y, int flags, void* ustc);
Mat src,img,tmp,dst,edged;
vector<vector<Point>> contours;
vector<Vec4i> hierarchy;
float pixelsPerCM = 0;
float test = 0;

 
int main(int argc, char** argv)
{	
    
    Mat gray, blurred;
    //Read the photo that we took
    if (argc > 1) {
        src = imread(argv[1]);
        if (src.empty()) {
            cerr << "Cannot read image: " << argv[1] << endl;
            return 1;
        }
    } else {
        src = Mat::zeros(480, 800, CV_8UC3);
        rectangle(src, Point(60,60), Point(160,160), Scalar::all(255), FILLED);
        circle(src, Point(510,290), 110, Scalar::all(255), FILLED);
    }
    string text = "";
    namedWindow("img");
    setMouseCallback("img", on_mouse, 0);
    Scalar color = Scalar(255, 0, 0);

    // 參考物質寬度(cm)
    float width = 2.0;
    int count = 0;

    //轉灰階 高斯模糊
    cvtColor(src, gray, COLOR_BGR2GRAY);
    GaussianBlur(gray, gray, Size(7, 7),0);
    //找邊緣
    Canny(gray,edged, 50, 100);
    Mat se = getStructuringElement(MORPH_RECT, Size(7, 7));
    //膨脹後 在縮減
    dilate(edged, edged, se);
    erode(edged, edged, se);
    //imshow("edged", edged);


    
    findContours(edged, contours, hierarchy, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE, Point());

    //從左至右排序
    struct contour_sorter // 'less' for contours
    {
        bool operator ()(const vector<Point>& a, const vector<Point>& b)
        {
            Rect ra(boundingRect(a));
            Rect rb(boundingRect(b));
            // scale factor for y should be larger than img.width
            return ((ra.x + 1000 * ra.y) < (rb.x + 1000 * rb.y));
        }
    };
    std::sort(contours.begin(), contours.end(), contour_sorter());
    

    for (size_t t = 0; t < contours.size(); t++) {
        //面積不夠大，直接忽略
        if (contourArea(contours[t]) < 1000)
            continue;
       
        
        RotatedRect minRect = minAreaRect(contours[t]);
        Mat boxPts;
        boxPoints(minRect, boxPts);

       
        //計算座標
        float tl_x = boxPts.at<float>(1, 0);
        float tl_y = boxPts.at<float>(1, 1);

        float tr_x = boxPts.at<float>(2, 0);
        float tr_y = boxPts.at<float>(2, 1);

        float br_x = boxPts.at<float>(3, 0);
        float br_y = boxPts.at<float>(3, 1);

        float bl_x = boxPts.at<float>(0, 0);
        float bl_y = boxPts.at<float>(0, 1);
        
        float mid_r_x = (tr_x + br_x) * 0.5;
        float mid_r_y = (tr_y + br_y) * 0.5;

        float mid_l_x = (tl_x + bl_x) * 0.5;
        float mid_l_y = (tl_y + bl_y) * 0.5;

        float mid_t_x = (tl_x + tr_x) * 0.5;
        float mid_t_y = (tl_y + tr_y) * 0.5;

        float mid_b_x = (bl_x + br_x) * 0.5;
        float mid_b_y = (bl_y + br_y) * 0.5;

        
      
        //circle(src, Point(tl_x, tl_y), 2, Scalar(0, 255, 0), 2);

        float pixelwidh = distanceCalculate(mid_r_x, mid_r_y, mid_l_x, mid_l_y);
        float pixelheight = distanceCalculate(mid_t_x, mid_t_y, mid_b_x, mid_b_y);

        //計算最左邊的pixel跟cm的比例
        if(pixelsPerCM == 0) pixelsPerCM = pixelwidh / width;
       
        //計算長寬
        float actualwidth = pixelwidh / pixelsPerCM;
        float actualheight = pixelheight / pixelsPerCM;

        RotatedRect rrt = minAreaRect(contours[t]);
        Point2f cpt = rrt.center;
        Mat result;
        
        
        double area = contourArea(contours[t]);
        double curvelen = arcLength(contours[t], true);
       
        circle(src, cpt, 2, Scalar(0, 255, 0), 2);
        drawContours(src, contours, t, Scalar(0, 0, 255),2);

        //把一個連續光滑曲線折線化去找出近似的形狀
        approxPolyDP(contours[t], result, 4, true);
        text = "";

        
        
        if (result.rows == 3) {
            cout << "triangle" << count << ": " << endl;
            text.append("triangle").append(to_string(count++));
            putText(src, text, cpt, FONT_HERSHEY_SIMPLEX, .7, color);
            cout << "Area: " << actualwidth * actualheight * 0.5 << endl;
        }
        if (result.rows >= 4 && result.rows <= 10) {
            cout << "rectangle" << count << ": " << endl;
            text.append("rectangle").append(to_string(count++));
            putText(src, text, cpt, FONT_HERSHEY_SIMPLEX, .7, color);
            cout << "Area: " << actualwidth* actualheight << endl;
        }
        if (result.rows > 10) {
            cout << "circle" << count << ": " << endl;
            text.append("circle").append(to_string(count++));
            putText(src, text, cpt, FONT_HERSHEY_SIMPLEX, .7, color);
            cout << "Area: " << pow((actualwidth + actualheight) * 0.25, 2) * VISION_PI << endl;
            
        }
        
        cout << "width = " << actualwidth << endl;
        cout << "height = " << actualheight << endl;
        
    }

    imshow("img", src);

    waitKey(0);
    
    
	return 0;
}

float distanceCalculate(float x1, float y1, float x2, float y2)
{
    float x = x1 - x2; //calculating number to square in next step
    float y = y1 - y2;
    float dist;

    dist = pow(x, 2) + pow(y, 2);       //calculating Euclidean distance
    dist = sqrt(dist);

    return dist;
}


void on_mouse(int event, int x, int y, int flags, void* ustc) {

    static Point pre_pt = Point(-1, -1);//初始座標 
    static Point cur_pt = Point(-1, -1);//實時座標
    Point cirpoint = Point(-1, -1);//圓心座標
    int pixelcount = 0;
    int r = 0;

    char temp[16];
    src.copyTo(img);
    if (event == EVENT_LBUTTONDOWN)//左鍵按下，讀取初始座標，並在影象上該點處劃圓 
    {
        src.copyTo(img);//將原始圖片複製到img中 
        std::snprintf(temp, sizeof(temp), "(%d,%d)", x, y);
        pre_pt = Point(x, y);
        putText(img, temp, pre_pt, FONT_HERSHEY_SIMPLEX, 0.5, Scalar( 0, 0, 255), 1, 8);//在視窗上顯示座標 
        circle(img, pre_pt, 2, Scalar(255, 0, 0, 0), FILLED, LINE_AA, 0);//劃圓 
        imshow("img", img);
    }
    else if (event == EVENT_MOUSEMOVE && !(flags & EVENT_FLAG_LBUTTON))//左鍵沒有按下的情況下滑鼠移動的處理函式 
    {
        img.copyTo(tmp);//將img複製到臨時影象tmp上，用於顯示實時座標 
        std::snprintf(temp, sizeof(temp), "(%d,%d)", x, y);
        cur_pt = Point(x, y);
       // putText(tmp, temp, cur_pt, FONT_HERSHEY_SIMPLEX, 0.5, Scalar( 0, 0, 255));//只是實時顯示滑鼠移動的座標 
        imshow("img", tmp);
    }
    else if (event == EVENT_MOUSEMOVE && (flags & EVENT_FLAG_LBUTTON))//左鍵按下時，滑鼠移動，則在影象上劃矩形 
    {
        img.copyTo(tmp);
        std::snprintf(temp, sizeof(temp), "(%d,%d)", x, y);
        cur_pt = Point(x, y);
        putText(tmp, temp, cur_pt, FONT_HERSHEY_SIMPLEX, 0.5, Scalar( 0, 0, 255));
        rectangle(tmp, pre_pt, cur_pt, Scalar(0, 255, 0, 0), 1, 8, 0);//在臨時影象上實時顯示滑鼠拖動時形成的矩形 
        imshow("img", tmp);
    }
    else if (event == EVENT_LBUTTONUP)//左鍵鬆開，將在影象上劃矩形 
    {
        src.copyTo(img);
        std::snprintf(temp, sizeof(temp), "(%d,%d)", x, y);
        cur_pt = Point(x, y);
        putText(img, temp, cur_pt, FONT_HERSHEY_SIMPLEX, 0.5, Scalar( 0, 0, 255));
        //circle(img, pre_pt, 2, Scalar(255, 0, 0, 0), CV_FILLED, CV_AA, 0);
        //rectangle(img, pre_pt, cur_pt, Scalar(0, 255, 0, 0), 1, 8, 0);//根據初始點和結束點，將矩形畫到img上 
        cirpoint.x = (pre_pt.x + cur_pt.x) / 2;
        cirpoint.y = (pre_pt.y + cur_pt.y) / 2;
        r = min(abs(pre_pt.x - cur_pt.x), abs(pre_pt.y - cur_pt.y));
        r = r / 2.0;



        circle(img, cirpoint, r, Scalar(0, 0, 225, 0), 1, 8, 0);//繪製第一個圓，半徑為100，圓心（350，300），線寬為7
        imshow("img", img);



        img.copyTo(tmp);
        //擷取矩形包圍的影象，並儲存到dst中 
        int width = abs(pre_pt.x - cur_pt.x);
        int height = abs(pre_pt.y - cur_pt.y);
        if (pixelsPerCM == 0) return;
        if (width == 0 || height == 0)
        {
            printf("width == 0 || height == 0");
            return;
        }


        pixelcount = 0;
        Rect roi = Rect(pre_pt, cur_pt) & Rect(0, 0, edged.cols, edged.rows);
        if (roi.empty()) return;
        pixelcount = countNonZero(edged(roi));
        cout << "selected region: " << endl;

        cout <<"length: " << pixelcount / pixelsPerCM << endl;

      /*  namedWindow("cut_image");
        imshow("cut_image", dst);
        waitKey(0);*/
    }
}
