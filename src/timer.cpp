#include"raylib.h"

static double lastupdatetime=0.0;

bool intervalpassed(double interval)
{
    double currenttime = GetTime();
    if (currenttime-lastupdatetime>=interval)
    {
        lastupdatetime=currenttime;
        return true;
    }
    return false;
}
