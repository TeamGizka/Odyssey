#ifndef SEFFECTHANDLER_H
#define SEFFECTHANDLER_H

class CGameEffect;

class CSEffectHandler
{
public:
    static void SetEffectCreator(CGameEffect* pEffect, unsigned long oidCreator);

    unsigned char m_aHandlerData[8];
};

#endif // SEFFECTHANDLER_H
