#pragma once
#include <iostream>
#include <time.h>
#pragma warning(disable:4996)

using namespace std;

//旧时间结构体
struct TimeStruct
{
    int year;
    int month;
    int day;
};

int getTime(string str);