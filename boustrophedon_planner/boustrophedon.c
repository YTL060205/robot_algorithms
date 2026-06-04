{\rtf1\ansi\ansicpg936\cocoartf2822
\cocoatextscaling0\cocoaplatform0{\fonttbl\f0\fswiss\fcharset0 Helvetica;}
{\colortbl;\red255\green255\blue255;}
{\*\expandedcolortbl;;}
\paperw11900\paperh16840\margl1440\margr1440\vieww11520\viewh8400\viewkind0
\pard\tx720\tx1440\tx2160\tx2880\tx3600\tx4320\tx5040\tx5760\tx6480\tx7200\tx7920\tx8640\pardirnatural\partightenfactor0

\f0\fs24 \cf0 #include <stdio.h>\
#include <stdlib.h>\
\
typedef struct \{\
    float x;\
    float y;\
\} Point2D;\
\
typedef struct \{\
    float map_w;\
    float map_h;\
    float line_step;\
\} BouPlanner;\
\
void Bou_Init(BouPlanner *pl, float w, float h, float step)\
\{\
    pl->map_w = w;\
    pl->map_h = h;\
    pl->line_step = step;\
\}\
\
int Bou_GenPath(BouPlanner *pl, Point2D *path_buf)\
\{\
    int cnt = 0;\
    float y = 0.0f;\
    int toggle = 1;\
    while(y < pl->map_h)\
    \{\
        if(toggle)\
        \{\
            path_buf[cnt++] = (Point2D)\{0.0f, y\};\
            path_buf[cnt++] = (Point2D)\{pl->map_w, y\};\
        \}\
        else\
        \{\
            path_buf[cnt++] = (Point2D)\{pl->map_w, y\};\
            path_buf[cnt++] = (Point2D)\{0.0f, y\};\
        \}\
        y += pl->line_step;\
        toggle = !toggle;\
    \}\
    return cnt;\
\}}