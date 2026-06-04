{\rtf1\ansi\ansicpg936\cocoartf2822
\cocoatextscaling0\cocoaplatform0{\fonttbl\f0\fswiss\fcharset0 Helvetica;}
{\colortbl;\red255\green255\blue255;}
{\*\expandedcolortbl;;}
\paperw11900\paperh16840\margl1440\margr1440\vieww11520\viewh8400\viewkind0
\pard\tx720\tx1440\tx2160\tx2880\tx3600\tx4320\tx5040\tx5760\tx6480\tx7200\tx7920\tx8640\pardirnatural\partightenfactor0

\f0\fs24 \cf0 #include <opencv/cv.h>\
#include <opencv/highgui.h>\
#include <stdio.h>\
\
int Camera_Calibrate(IplImage **img_list, int img_num, CvSize pattern_size,\
                     CvMat *out_mtx, CvMat *out_dist)\
\{\
    CvMat *obj_points = cvCreateMat(0,3,CV_64F);\
    CvMat *img_points = cvCreateMat(0,2,CV_64F);\
    CvMat point_buf;\
\
    for(int y=0; y<pattern_size.height; y++)\
    \{\
        for(int x=0; x<pattern_size.width; x++)\
        \{\
            double pt[3] = \{(double)x, (double)y, 0.0\};\
            cvPush(obj_points, pt);\
        \}\
    \}\
\
    for(int i=0; i<img_num; i++)\
    \{\
        IplImage *gray = cvCreateImage(cvGetSize(img_list[i]), IPL_DEPTH_8U, 1);\
        cvCvtColor(img_list[i], gray, CV_BGR2GRAY);\
        CvSeq *corners = cvCreateSeq(CV_SEQ_ELTYPE_POINT, sizeof(CvSeq), sizeof(CvPoint2D32f), cvGetSeqAllocator(img_points));\
        int found = cvFindChessboardCorners(gray, pattern_size, corners);\
        if(found)\
        \{\
            cvAppend(img_points, corners);\
            cvGetRows(obj_points, &point_buf, 0, pattern_size.width*pattern_size.height);\
            cvPushMultiple(obj_points, pattern_size.width*pattern_size.height, point_buf.data.db);\
        \}\
        cvReleaseImage(&gray);\
    \}\
\
    CvMat *rvecs = cvCreateMat(img_num,1,CV_64FC3);\
    CvMat *tvecs = cvCreateMat(img_num,1,CV_64FC3);\
    cvCalibrateCamera(obj_points, img_points, cvGetSize(img_list[0]), out_mtx, out_dist, rvecs, tvecs, CV_CALIB_ZERO_TANGENT_DIST);\
    cvReleaseMat(&obj_points);\
    cvReleaseMat(&img_points);\
    cvReleaseMat(&rvecs);\
    cvReleaseMat(&tvecs);\
    return 0;\
\}}