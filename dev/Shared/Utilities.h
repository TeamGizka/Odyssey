#ifndef UTILITIES_H
#define UTILITIES_H

class Utilities
{
public:
    static Utilities* GetUtilities();
    static unsigned __int64 GetTimeStamp();

    static Utilities* s_pUtilities;
};

#endif // UTILITIES_H
