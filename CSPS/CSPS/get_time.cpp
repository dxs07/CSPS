#include "get_time.h"

//计算时间实现函数
int CountTheDays(int startYear, int startMonth, int startDay, int endYear, int endMonth, int endDay) {

    int daysPassed = 0;
    int month[13] = { 0,31,28,31,30,31,30,31,31,30,31,30,31 };

    if (endYear - startYear == 0)
    {
        if ((startYear % 4 == 0 && startYear % 100 != 0) || (startYear % 400 == 0))
            month[2] = 29;

        for (int i = startMonth; i < endMonth; i++)
        {
            if (i == startMonth)
                daysPassed = month[i] - startDay;
            else
                daysPassed += month[i];
        }

        daysPassed += endDay;

        if (startMonth == endMonth)
            daysPassed = endDay - startDay;

        return daysPassed;
    }
    else {

        for (int i = startYear; i < endYear; i++)
        {
            if (i % 4 == 0 && i % 100 != 0 || i % 400 == 0)
                daysPassed += 366;
            else
                daysPassed += 365;
        }

        if (startYear % 4 == 0 && startYear % 100 != 0 || startYear % 400 == 0)
            month[2] = 29;

        for (int i = 1; i < startMonth; i++)
            daysPassed -= month[i];

        daysPassed -= startDay;

        if (endYear % 4 == 0 && endYear % 100 != 0 || endYear % 400 == 0)
            month[2] = 29;
        else
            month[2] = 28;

        for (int i = 1; i < endMonth; i++)
            daysPassed += month[i];

        daysPassed += endDay;

        return daysPassed;
    }
}

int getTime(string str) {
    //获取旧时间
    //string str = "2022-07-14";

    TimeStruct oldTime;
    oldTime.year = atoi(str.substr(0, 4).c_str());
    oldTime.month = atoi(str.substr(5, 2).c_str());
    oldTime.day = atoi(str.substr(8, 2).c_str());

    //获取新时间
    time_t GetTime;
    struct tm* nowTime;

    time(&GetTime);
    nowTime = localtime(&GetTime);

    //计算时间
    int day = CountTheDays(oldTime.year, oldTime.month, oldTime.day, nowTime->tm_year + 1900, nowTime->tm_mon + 1, nowTime->tm_mday);

    return day;
}