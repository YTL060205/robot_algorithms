{\rtf1\ansi\ansicpg936\cocoartf2822
\cocoatextscaling0\cocoaplatform0{\fonttbl\f0\fswiss\fcharset0 Helvetica;}
{\colortbl;\red255\green255\blue255;}
{\*\expandedcolortbl;;}
\paperw11900\paperh16840\margl1440\margr1440\vieww11520\viewh8400\viewkind0
\pard\tx720\tx1440\tx2160\tx2880\tx3600\tx4320\tx5040\tx5760\tx6480\tx7200\tx7920\tx8640\pardirnatural\partightenfactor0

\f0\fs24 \cf0 #include <stdio.h>\
\
typedef struct \{\
    float kp;\
    float ki;\
    float kd;\
    float err_last;\
    float err_sum;\
\} FuzzyPID;\
\
void FuzzyPID_Init(FuzzyPID *pid)\
\{\
    pid->kp = 0.1f;\
    pid->ki = 0.01f;\
    pid->kd = 0.005f;\
    pid->err_last = 0.0f;\
    pid->err_sum = 0.0f;\
\}\
\
void Fuzzy_Adjust(FuzzyPID *pid, float err, float err_dot, float *dkp, float *dki, float *dkd)\
\{\
    *dkp = 0.0f;\
    *dki = 0.0f;\
    *dkd = 0.0f;\
    pid->kp += *dkp;\
    pid->ki += *dki;\
    pid->kd += *dkd;\
\}\
\
float PID_Calc(FuzzyPID *pid, float setpoint, float feedback)\
\{\
    float err = setpoint - feedback;\
    float err_dot = err - pid->err_last;\
    float dkp,dki,dkd;\
    Fuzzy_Adjust(pid, err, err_dot, &dkp, &dki, &dkd);\
    pid->err_sum += err;\
    float out = pid->kp * err + pid->ki * pid->err_sum + pid->kd * err_dot;\
    pid->err_last = err;\
    return out;\
\}}