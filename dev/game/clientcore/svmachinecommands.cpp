#include <math.h>

#include "svmachinecommands.h"
#include "../Shared/Utilities.h"
#include "../Shared/Synchronization/CriticalSection.h"
#include "../Shared/BaseClasses/ECRandInternal.h"
#include "coptions.h"
#include "sscriptevent.h"
#include "cclientexoapp.h"
#include "ccreature.h"
#include "cobject.h"
#include "cparty.h"

// PC 0x0064DF50
int CVirtualMachineCommands::ExecuteCommandPrintInteger(int nCommandId, int nParameters)
{
    int nValue;
    int bPrintToLog;
    if (!g_pVirtualMachine->StackPopInteger(&nValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&bPrintToLog))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064E0F0
int CVirtualMachineCommands::ExecuteCommandPrintString(int nCommandId, int nParameters)
{
    ECBase::ECString sValue;
    int bPrintToLog;
    if (!g_pVirtualMachine->StackPopString(&sValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&bPrintToLog))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064E1A0
int CVirtualMachineCommands::ExecuteCommandPrintObject(int nCommandId, int nParameters)
{
    unsigned long oidValue;
    int bPrintToLog;
    if (!g_pVirtualMachine->StackPopObject(&oidValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&bPrintToLog))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064E1F0
int CVirtualMachineCommands::ExecuteCommandPrintVector(int nCommandId, int nParameters)
{
    Vector3 vValue(0.0f, 0.0f, 0.0f);
    int bPrintToLog;
    if (!g_pVirtualMachine->StackPopVector(&vValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&bPrintToLog))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064E960
int CVirtualMachineCommands::ExecuteCommandGetLowResTimer(int nCommandId, int nParameters)
{
    if (!g_pVirtualMachine->StackPushInteger(ECBase::GetTickCount()))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064EAB0
int CVirtualMachineCommands::ExecuteCommandRandom(int nCommandId, int nParameters)
{
    int nMaxInteger;
    int nRandom = 0;
    if (!g_pVirtualMachine->StackPopInteger(&nMaxInteger))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (nMaxInteger != 0)
    {
        nRandom = Utilities::GetRandom()->Rand() % nMaxInteger;
        if (nMaxInteger < 0)
        {
            nRandom = -nRandom;
        }
    }
    if (!g_pVirtualMachine->StackPushInteger(nRandom))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064EB80
int CVirtualMachineCommands::ExecuteCommandAbs(int nCommandId, int nParameters)
{
    int nValue;
    if (!g_pVirtualMachine->StackPopInteger(&nValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPushInteger(abs(nValue)))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064EBD0
int CVirtualMachineCommands::ExecuteCommandFabs(int nCommandId, int nParameters)
{
    float fValue;
    if (!g_pVirtualMachine->StackPopFloat(&fValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    float fResult = fabs(fValue);
    if (!g_pVirtualMachine->StackPushFloat(fResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064EC30
int CVirtualMachineCommands::ExecuteCommandCos(int nCommandId, int nParameters)
{
    float fValue;
    if (!g_pVirtualMachine->StackPopFloat(&fValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    float fResult = cos(fValue);
    if (!g_pVirtualMachine->StackPushFloat(fResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064EC90
int CVirtualMachineCommands::ExecuteCommandSin(int nCommandId, int nParameters)
{
    float fValue;
    if (!g_pVirtualMachine->StackPopFloat(&fValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    float fResult = sin(fValue);
    if (!g_pVirtualMachine->StackPushFloat(fResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064ECF0
int CVirtualMachineCommands::ExecuteCommandTan(int nCommandId, int nParameters)
{
    float fValue;
    if (!g_pVirtualMachine->StackPopFloat(&fValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    float fResult = tan(fValue);
    if (!g_pVirtualMachine->StackPushFloat(fResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064ED50
int CVirtualMachineCommands::ExecuteCommandAcos(int nCommandId, int nParameters)
{
    float fValue;
    if (!g_pVirtualMachine->StackPopFloat(&fValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    float fResult = acos(fValue);
    if (!g_pVirtualMachine->StackPushFloat(fResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064EDB0
int CVirtualMachineCommands::ExecuteCommandAsin(int nCommandId, int nParameters)
{
    float fValue;
    if (!g_pVirtualMachine->StackPopFloat(&fValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    float fResult = asin(fValue * (PI / 180.0f));
    if (!g_pVirtualMachine->StackPushFloat(fResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064EE20
int CVirtualMachineCommands::ExecuteCommandAtan(int nCommandId, int nParameters)
{
    float fValue;
    if (!g_pVirtualMachine->StackPopFloat(&fValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    float fResult = atan(fValue * (PI / 180.0f));
    if (!g_pVirtualMachine->StackPushFloat(fResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064EE90
int CVirtualMachineCommands::ExecuteCommandLog(int nCommandId, int nParameters)
{
    float fValue;
    if (!g_pVirtualMachine->StackPopFloat(&fValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    float fResult = 0.0f;
    if (fValue > 0.0f)
    {
        fResult = log(fValue);
    }
    if (!g_pVirtualMachine->StackPushFloat(fResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064EFA0
int CVirtualMachineCommands::ExecuteCommandSqrt(int nCommandId, int nParameters)
{
    float fValue;
    if (!g_pVirtualMachine->StackPopFloat(&fValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    float fResult = fValue > 0.0f ? sqrt(fValue) : 0.0f;
    if (!g_pVirtualMachine->StackPushFloat(fResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064F010
int CVirtualMachineCommands::ExecuteCommandIsVectorEmpty(int nCommandId, int nParameters)
{
    Vector3 vValue(0.0f, 0.0f, 0.0f);
    if (!g_pVirtualMachine->StackPopVector(&vValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    BOOL bEmpty = FALSE;
    if (vValue.x == 0.0f && vValue.y == 0.0f && vValue.z == 0.0f)
    {
        bEmpty = TRUE;
    }
    if (!g_pVirtualMachine->StackPushInteger(bEmpty))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064F0A0
int CVirtualMachineCommands::ExecuteCommandVector(int nCommandId, int nParameters)
{
    Vector3 vValue(0.0f, 0.0f, 0.0f);
    if (!g_pVirtualMachine->StackPopFloat(&vValue.x))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopFloat(&vValue.y))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopFloat(&vValue.z))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPushVector(vValue))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064F120
int CVirtualMachineCommands::ExecuteCommandGetVectorMagnitude(int nCommandId, int nParameters)
{
    Vector3 vValue(0.0f, 0.0f, 0.0f);
    if (!g_pVirtualMachine->StackPopVector(&vValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    float fMagnitude = sqrtf(vValue.x * vValue.x + vValue.y * vValue.y + vValue.z * vValue.z);
    if (!g_pVirtualMachine->StackPushFloat(fMagnitude))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064F3A0
int CVirtualMachineCommands::ExecuteCommandIntToFloat(int nCommandId, int nParameters)
{
    int nValue;
    if (!g_pVirtualMachine->StackPopInteger(&nValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    float fValue = (float)nValue;
    if (!g_pVirtualMachine->StackPushFloat(fValue))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064F3F0
int CVirtualMachineCommands::ExecuteCommandFloatToInt(int nCommandId, int nParameters)
{
    float fValue;
    if (!g_pVirtualMachine->StackPopFloat(&fValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPushInteger((int)fValue))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064FD70
int CVirtualMachineCommands::ExecuteCommandFeetToMeters(int nCommandId, int nParameters)
{
    float fFeet;
    if (!g_pVirtualMachine->StackPopFloat(&fFeet))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPushFloat(fFeet * 0.3048f))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064FDD0
int CVirtualMachineCommands::ExecuteCommandYardsToMeters(int nCommandId, int nParameters)
{
    float fYards;
    if (!g_pVirtualMachine->StackPopFloat(&fYards))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPushFloat(fYards * 0.9114f))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064E250
int CVirtualMachineCommands::ExecuteCommandPrintToLogAndFlush(int nCommandId, int nParameters)
{
    ECBase::ECString* psMessage;
    if (!g_pVirtualMachine->StackPeekString(&psMessage, 0))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    g_pVirtualMachine->StackPopElements(1);
    return VM_SUCCESS;
}

// PC 0x0064EF00
int CVirtualMachineCommands::ExecuteCommandPow(int nCommandId, int nParameters)
{
    float fBase;
    float fExponent;
    if (!g_pVirtualMachine->StackPopFloat(&fBase))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopFloat(&fExponent))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    float fResult = fBase != 0.0f || fExponent >= 0.0f ? pow(fBase, fExponent) : 0.0f;
    if (!g_pVirtualMachine->StackPushFloat(fResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064F1B0
int CVirtualMachineCommands::ExecuteCommandGetVectorNormalize(int nCommandId, int nParameters)
{
    Vector3 vValue(0.0f, 0.0f, 0.0f);
    Vector3 vResult(0.0f, 0.0f, 0.0f);
    if (!g_pVirtualMachine->StackPopVector(&vValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (vValue.x != 0.0f && vValue.y != 0.0f && vValue.z != 0.0f)
    {
        vResult = Vector3::Normalize(vValue);
    }
    if (!g_pVirtualMachine->StackPushVector(vResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064F260
int CVirtualMachineCommands::ExecuteCommandAngleToVector(int nCommandId, int nParameters)
{
    Vector3 vResult(0.0f, 0.0f, 0.0f);
    float fAngle;
    if (!g_pVirtualMachine->StackPopFloat(&fAngle))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    float fSin;
    float fCos;
    SinCos(-fAngle * (PI / 180.0f), &fSin, &fCos);
    vResult = Vector3(fSin, fCos, 0.0f);
    if (!g_pVirtualMachine->StackPushVector(vResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064F310
int CVirtualMachineCommands::ExecuteCommandVectorToAngle(int nCommandId, int nParameters)
{
    Vector3 vValue(0.0f, 0.0f, 0.0f);
    if (!g_pVirtualMachine->StackPopVector(&vValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    vValue = Vector3::Normalize(vValue);
    float fAngle = Vector3::GetFacing(vValue);
    if (!g_pVirtualMachine->StackPushFloat(fAngle))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064F440
int CVirtualMachineCommands::ExecuteCommandIntToString(int nCommandId, int nParameters)
{
    ECBase::ECString sResult;
    int nValue;
    if (!g_pVirtualMachine->StackPopInteger(&nValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    sResult = nValue;
    if (!g_pVirtualMachine->StackPushString(sResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064F510
int CVirtualMachineCommands::ExecuteCommandHexStringToInt(int nCommandId, int nParameters)
{
    ECBase::ECString sValue;
    if (!g_pVirtualMachine->StackPopString(&sValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPushInteger(sValue.AsINT()))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064F7C0
int CVirtualMachineCommands::ExecuteCommandStringToFloat(int nCommandId, int nParameters)
{
    ECBase::ECString sValue;
    if (!g_pVirtualMachine->StackPopString(&sValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    float fValue = sValue.AsFLOAT();
    if (!g_pVirtualMachine->StackPushFloat(fValue))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064F890
int CVirtualMachineCommands::ExecuteCommandObjectToString(int nCommandId, int nParameters)
{
    ECBase::ECString sResult;
    unsigned long oidValue;
    if (!g_pVirtualMachine->StackPopObject(&oidValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    sResult.Format(L"%d", oidValue);
    if (!g_pVirtualMachine->StackPushString(sResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064F9D0
int CVirtualMachineCommands::ExecuteCommandVectorToString(int nCommandId, int nParameters)
{
    Vector3 vValue(0.0f, 0.0f, 0.0f);
    ECBase::ECString sResult;
    if (!g_pVirtualMachine->StackPopVector(&vValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    sResult.Format(L"%f %f %f", vValue.x, vValue.y, vValue.z);
    if (!g_pVirtualMachine->StackPushString(sResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064FAD0
int CVirtualMachineCommands::ExecuteCommandStringToVector(int nCommandId, int nParameters)
{
    ECBase::ECString sValue;
    Vector3 vResult(0.0f, 0.0f, 0.0f);
    if (!g_pVirtualMachine->StackPopString(&sValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    sValue.Format(L"%f %f %f", &vResult.x, &vResult.y, &vResult.z);
    if (!g_pVirtualMachine->StackPushVector(vResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064FBC0
int CVirtualMachineCommands::ExecuteCommandIntToHexString(int nCommandId, int nParameters)
{
    ECBase::ECString sResult;
    int nValue;
    if (!g_pVirtualMachine->StackPopInteger(&nValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    sResult.Format(L"0x%08x", nValue);
    if (!g_pVirtualMachine->StackPushString(sResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064FCA0
int CVirtualMachineCommands::ExecuteCommandIntToChar(int nCommandId, int nParameters)
{
    ECBase::ECString sResult;
    int nValue;
    if (!g_pVirtualMachine->StackPopInteger(&nValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    sResult = (char)nValue;
    if (!g_pVirtualMachine->StackPushString(sResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064FE30
int CVirtualMachineCommands::ExecuteCommandStringUpperCase(int nCommandId, int nParameters)
{
    ECBase::ECString sValue;
    ECBase::ECString sResult;
    if (!g_pVirtualMachine->StackPopString(&sValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    sValue.UpperCase(sResult);
    if (!g_pVirtualMachine->StackPushString(sResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064FF30
int CVirtualMachineCommands::ExecuteCommandStringLowerCase(int nCommandId, int nParameters)
{
    ECBase::ECString sValue;
    ECBase::ECString sResult;
    if (!g_pVirtualMachine->StackPopString(&sValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    sValue.LowerCase(sResult);
    if (!g_pVirtualMachine->StackPushString(sResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00650030
int CVirtualMachineCommands::ExecuteCommandStringRight(int nCommandId, int nParameters)
{
    ECBase::ECString sValue;
    ECBase::ECString sResult;
    int nCount;
    if (!g_pVirtualMachine->StackPopString(&sValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nCount))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    sResult = sValue.Right(nCount);
    if (!g_pVirtualMachine->StackPushString(sResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00650170
int CVirtualMachineCommands::ExecuteCommandStringLeft(int nCommandId, int nParameters)
{
    ECBase::ECString sValue;
    ECBase::ECString sResult;
    int nCount;
    if (!g_pVirtualMachine->StackPopString(&sValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nCount))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    sResult = sValue.Left(nCount);
    if (!g_pVirtualMachine->StackPushString(sResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x006502B0
int CVirtualMachineCommands::ExecuteCommandInsertString(int nCommandId, int nParameters)
{
    ECBase::ECString sString;
    ECBase::ECString sDestination;
    int nPosition;
    if (!g_pVirtualMachine->StackPopString(&sDestination))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopString(&sString))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nPosition))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    sDestination.Insert(sString, nPosition);
    if (!g_pVirtualMachine->StackPushString(sDestination))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x006503F0
int CVirtualMachineCommands::ExecuteCommandSubString(int nCommandId, int nParameters)
{
    ECBase::ECString sValue;
    ECBase::ECString sResult;
    int nStart;
    int nCount;
    if (!g_pVirtualMachine->StackPopString(&sValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nStart))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nCount))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    sResult = sValue.SubString(nStart, nCount);
    if (!g_pVirtualMachine->StackPushString(sResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00650550
int CVirtualMachineCommands::ExecuteCommandFindSubString(int nCommandId, int nParameters)
{
    ECBase::ECString sValue;
    ECBase::ECString sSubString;
    int nStart;
    if (!g_pVirtualMachine->StackPopString(&sValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopString(&sSubString))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nStart))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPushInteger(sValue.Find(sSubString, nStart)))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00650680
int CVirtualMachineCommands::ExecuteCommandGetStringByStringId(int nCommandId, int nParameters)
{
    int nStringId = 0;
    if (!g_pVirtualMachine->StackPopInteger(&nStringId))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    TlkString lsString(nStringId);
    if (!g_pVirtualMachine->StackPushString(lsString.GetString()))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00652860
CVirtualMachineCommands::~CVirtualMachineCommands()
{
    if (m_pCommands != NULL)
    {
        delete m_pCommands;
        m_pCommands = NULL;
    }
}

// PC 0x00651240
int CVirtualMachineCommands::ExecuteCommandPlayCutscene(int nCommandId, int nParameters)
{
    unsigned long oidCutscene = VM_OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopObject(&oidCutscene))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00651610
int CVirtualMachineCommands::ExecuteCommandGetParty(int nCommandId, int nParameters)
{
    unsigned long oidObject;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPushObject(VM_OBJECT_INVALID))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00651780
int CVirtualMachineCommands::ExecuteCommandShowTutorial(int nCommandId, int nParameters)
{
    int nTutorial = 0;
    if (!g_pVirtualMachine->StackPopInteger(&nTutorial))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00651AB0
int CVirtualMachineCommands::ExecuteCommandGetPlatform(int nCommandId, int nParameters)
{
    if (!g_pVirtualMachine->StackPushInteger(PLATFORM_PC))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00653C30
int CVirtualMachineCommands::ExecuteCommandGetDebugHelpersEnabled(int nCommandId, int nParameters)
{
    if (!g_pVirtualMachine->StackPushInteger(FALSE))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00654CB0
int CVirtualMachineCommands::ExecuteCommandGetGameDifficulty(int nCommandId, int nParameters)
{
    if (!g_pVirtualMachine->StackPushInteger(g_pClientOptions->m_attrDifficultyLevel.GetValue()))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00654CE0
int CVirtualMachineCommands::ExecuteCommandGetGraphicsDetailLevel(int nCommandId, int nParameters)
{
    if (!g_pVirtualMachine->StackPushInteger(g_pClientOptions->m_attrGraphicsDetailLevel.GetValue()))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00654D40
int CVirtualMachineCommands::ExecuteCommandGetCurrentScriptName(int nCommandId, int nParameters)
{
    ECBase::ECString& sScriptName = g_pVirtualMachine->m_aScripts[g_pVirtualMachine->GetRecursionLevel()].m_sName;
    if (!g_pVirtualMachine->StackPushString(sScriptName))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00650740
int CVirtualMachineCommands::ExecuteCommandGetEventInteger(int nCommandId, int nParameters)
{
    CScriptEvent* pEvent;
    int nIndex;
    if (!g_pVirtualMachine->StackPopEngineStructure(ENGINE_STRUCTURE_EVENT, (void**)&pEvent))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nIndex))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    int nValue = -1;
    if (pEvent != NULL)
    {
        nValue = pEvent->GetInteger(nIndex);
    }
    if (!g_pVirtualMachine->StackPushInteger(nValue))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    if (pEvent != NULL)
    {
        delete pEvent;
    }
    return VM_SUCCESS;
}

// PC 0x006507C0
int CVirtualMachineCommands::ExecuteCommandSetEventInteger(int nCommandId, int nParameters)
{
    CScriptEvent* pEvent;
    int nIndex;
    int nValue;
    if (!g_pVirtualMachine->StackPopEngineStructure(ENGINE_STRUCTURE_EVENT, (void**)&pEvent))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nIndex))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (pEvent != NULL)
    {
        pEvent->SetInteger(nIndex, nValue);
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(ENGINE_STRUCTURE_EVENT, pEvent))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    if (pEvent != NULL)
    {
        delete pEvent;
    }
    return VM_SUCCESS;
}

// PC 0x00650860
int CVirtualMachineCommands::ExecuteCommandGetEventFloat(int nCommandId, int nParameters)
{
    CScriptEvent* pEvent;
    int nIndex;
    if (!g_pVirtualMachine->StackPopEngineStructure(ENGINE_STRUCTURE_EVENT, (void**)&pEvent))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nIndex))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    float fValue = pEvent->GetFloat(nIndex);
    if (!g_pVirtualMachine->StackPushFloat(fValue))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    if (pEvent != NULL)
    {
        delete pEvent;
    }
    return VM_SUCCESS;
}

// PC 0x006508F0
int CVirtualMachineCommands::ExecuteCommandSetEventFloat(int nCommandId, int nParameters)
{
    CScriptEvent* pEvent;
    int nIndex;
    float fValue;
    if (!g_pVirtualMachine->StackPopEngineStructure(ENGINE_STRUCTURE_EVENT, (void**)&pEvent))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nIndex))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopFloat(&fValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    pEvent->SetFloat(nIndex, fValue);
    if (!g_pVirtualMachine->StackPushEngineStructure(ENGINE_STRUCTURE_EVENT, pEvent))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    if (pEvent != NULL)
    {
        delete pEvent;
    }
    return VM_SUCCESS;
}

// PC 0x00650990
int CVirtualMachineCommands::ExecuteCommandGetEventObject(int nCommandId, int nParameters)
{
    CScriptEvent* pEvent;
    int nIndex;
    if (!g_pVirtualMachine->StackPopEngineStructure(ENGINE_STRUCTURE_EVENT, (void**)&pEvent))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nIndex))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPushObject(pEvent->GetObjectID(nIndex)))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    if (pEvent != NULL)
    {
        delete pEvent;
    }
    return VM_SUCCESS;
}

// PC 0x00650A10
int CVirtualMachineCommands::ExecuteCommandSetEventObject(int nCommandId, int nParameters)
{
    CScriptEvent* pEvent;
    int nIndex;
    unsigned long oidValue;
    if (!g_pVirtualMachine->StackPopEngineStructure(ENGINE_STRUCTURE_EVENT, (void**)&pEvent))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nIndex))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopObject(&oidValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    pEvent->SetObjectID(nIndex, oidValue);
    if (!g_pVirtualMachine->StackPushEngineStructure(ENGINE_STRUCTURE_EVENT, pEvent))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    if (pEvent != NULL)
    {
        delete pEvent;
    }
    return VM_SUCCESS;
}

// PC 0x006581B0
int CVirtualMachineCommands::ExecuteCommandIsEventValid(int nCommandId, int nParameters)
{
    CScriptEvent* pEvent;
    if (!g_pVirtualMachine->StackPopEngineStructure(ENGINE_STRUCTURE_EVENT, (void**)&pEvent))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    BOOL bValid = FALSE;
    if (pEvent != NULL && pEvent->m_nEventType != 0)
    {
        bValid = TRUE;
    }
    if (!g_pVirtualMachine->StackPushInteger(bValid))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    if (pEvent != NULL)
    {
        delete pEvent;
    }
    return VM_SUCCESS;
}

// PC 0x006582A0
int CVirtualMachineCommands::ExecuteCommandGetEventCreator(int nCommandId, int nParameters)
{
    CScriptEvent* pEvent = NULL;
    unsigned long oidCreator = VM_OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopEngineStructure(ENGINE_STRUCTURE_EVENT, (void**)&pEvent))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (pEvent != NULL)
    {
        oidCreator = pEvent->m_nCaller;
    }
    if (!g_pVirtualMachine->StackPushObject(oidCreator))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    if (pEvent != NULL)
    {
        delete pEvent;
    }
    return VM_SUCCESS;
}

// PC 0x00658310
int CVirtualMachineCommands::ExecuteCommandSetEventCreator(int nCommandId, int nParameters)
{
    CScriptEvent* pEvent;
    unsigned long oidCreator;
    if (!g_pVirtualMachine->StackPopEngineStructure(ENGINE_STRUCTURE_EVENT, (void**)&pEvent))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopObject(&oidCreator))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (pEvent != NULL)
    {
        pEvent->m_nCaller = oidCreator;
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(ENGINE_STRUCTURE_EVENT, pEvent))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    if (pEvent != NULL)
    {
        delete pEvent;
    }
    return VM_SUCCESS;
}

// PC 0x00658390
int CVirtualMachineCommands::ExecuteCommandGetEventType(int nCommandId, int nParameters)
{
    CScriptEvent* pEvent;
    if (!g_pVirtualMachine->StackPopEngineStructure(ENGINE_STRUCTURE_EVENT, (void**)&pEvent))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    int nEventType = 0;
    if (pEvent != NULL)
    {
        nEventType = pEvent->m_nEventType;
    }
    if (!g_pVirtualMachine->StackPushInteger(nEventType))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    if (pEvent != NULL)
    {
        delete pEvent;
    }
    return VM_SUCCESS;
}

// PC 0x006583F0
int CVirtualMachineCommands::ExecuteCommandSetEventType(int nCommandId, int nParameters)
{
    CScriptEvent* pEvent;
    int nEventType;
    if (!g_pVirtualMachine->StackPopEngineStructure(ENGINE_STRUCTURE_EVENT, (void**)&pEvent))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nEventType))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (pEvent != NULL)
    {
        pEvent->m_nEventType = nEventType;
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(ENGINE_STRUCTURE_EVENT, pEvent))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    if (pEvent != NULL)
    {
        delete pEvent;
    }
    return VM_SUCCESS;
}

// PC 0x00650F90
int CVirtualMachineCommands::ExecuteCommandGetAreaFromLocation(int nCommandId, int nParameters)
{
    CScriptLocation* pLocation = NULL;
    if (!g_pVirtualMachine->StackPopEngineStructure(ENGINE_STRUCTURE_LOCATION, (void**)&pLocation))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    unsigned long oidArea = pLocation->m_oidArea;
    if (!g_pVirtualMachine->StackPushObject(oidArea))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    if (pLocation != NULL)
    {
        delete pLocation;
    }
    return VM_SUCCESS;
}

// PC 0x00651000
int CVirtualMachineCommands::ExecuteCommandSetLocationArea(int nCommandId, int nParameters)
{
    CScriptLocation* pLocation = NULL;
    unsigned long oidArea;
    if (!g_pVirtualMachine->StackPopEngineStructure(ENGINE_STRUCTURE_LOCATION, (void**)&pLocation))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopObject(&oidArea))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    pLocation->m_oidArea = oidArea;
    if (!g_pVirtualMachine->StackPushEngineStructure(ENGINE_STRUCTURE_LOCATION, pLocation))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    if (pLocation != NULL)
    {
        delete pLocation;
    }
    return VM_SUCCESS;
}

// PC 0x0065E520
int CVirtualMachineCommands::ExecuteCommandGetAutoPauseCombatStatus(int nCommandId, int nParameters)
{
    if (!g_pVirtualMachine->StackPushInteger(g_pClientOptions->m_attrAutoPauseCombat.GetValue()))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00661870
int CVirtualMachineCommands::ExecuteCommandGetPCSpeaker(int nCommandId, int nParameters)
{
    unsigned long oidSpeaker = VM_OBJECT_INVALID;
    if (m_bValidObject == TRUE)
    {
        oidSpeaker = g_pAppManager->GetPlayerCreatureId();
    }
    if (!g_pVirtualMachine->StackPushObject(oidSpeaker))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00666340
int CVirtualMachineCommands::ExecuteCommandGetShowSpecialMoveFloaties(int nCommandId, int nParameters)
{
    if (!g_pVirtualMachine->StackPushInteger(g_pClientOptions->m_attrShowSpecialMoveFloaties.GetValue()))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00666B10
int CVirtualMachineCommands::ExecuteCommandGetGamePlotAssist(int nCommandId, int nParameters)
{
    if (!g_pVirtualMachine->StackPushInteger(g_pClientOptions->m_attrPlotAssist.GetValue()))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00660A20
int CVirtualMachineCommands::ExecuteCommandIsHero(int nCommandId, int nParameters)
{
    unsigned long oidCreature;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    BOOL bHero = FALSE;
    CCObject* pObject = g_pAppManager->GetObjectById(oidCreature);
    if (pObject != NULL && pObject->AsCreature() != NULL && pObject->AsCreature()->m_bIsHero == TRUE)
    {
        bHero = TRUE;
    }
    if (!g_pVirtualMachine->StackPushInteger(bHero))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00666450
int CVirtualMachineCommands::ExecuteCommandIsHumanoid(int nCommandId, int nParameters)
{
    unsigned long oidCreature;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    bool bHumanoid = false;
    CCObject* pObject = g_pAppManager->GetObjectById(oidCreature);
    if (pObject != NULL && pObject->AsCreature() != NULL && pObject->AsCreature()->IsHumanoid())
    {
        bHumanoid = true;
    }
    if (!g_pVirtualMachine->StackPushInteger(bHumanoid))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00652890
void CVirtualMachineCommands::ReportError(ECBase::ECString& sError, int nError)
{
    ECBase::ECString sMessage;
    ECBase::ECString sTag;
    CCObject* pObject = g_pAppManager->GetObjectById(m_oidObject);
    if (pObject != NULL)
    {
        sTag = pObject->m_sTag;
    }
}

// PC 0x00659030
int CVirtualMachineCommands::ExecuteCommandGetEventTarget(int nCommandId, int nParameters)
{
    CScriptEvent* pEvent;
    if (!g_pVirtualMachine->StackPopEngineStructure(ENGINE_STRUCTURE_EVENT, (void**)&pEvent))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    unsigned long oidTarget = pEvent->m_nTarget;
    if (!g_pVirtualMachine->StackPushObject(oidTarget))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    if (pEvent != NULL)
    {
        delete pEvent;
    }
    return VM_SUCCESS;
}

// PC 0x00659B10
int CVirtualMachineCommands::ExecuteCommandIsPlot(int nCommandId, int nParameters)
{
    unsigned long oidObject;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    bool bPlot = false;
    CCObject* pObject = g_pAppManager->GetObjectById(oidObject);
    if (pObject != NULL)
    {
        bPlot = pObject->m_bPlot;
    }
    if (!g_pVirtualMachine->StackPushInteger(bPlot))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065A3A0
int CVirtualMachineCommands::ExecuteCommandIsDead(int nCommandId, int nParameters)
{
    unsigned long oidObject;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    int bDead = FALSE;
    CCObject* pObject = g_pAppManager->GetObjectById(oidObject);
    if (pObject != NULL)
    {
        bDead = pObject->HasNoPendingActions();
    }
    if (!g_pVirtualMachine->StackPushInteger(bDead))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00660C90
int CVirtualMachineCommands::ExecuteCommandIsControlled(int nCommandId, int nParameters)
{
    unsigned long oidCreature;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    BOOL bControlled = g_pAppManager->GetParty()->IsMemberId(oidCreature);
    if (!g_pVirtualMachine->StackPushInteger(bControlled))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00661190
int CVirtualMachineCommands::ExecuteCommandGetFollowerApproval(int nCommandId, int nParameters)
{
    unsigned long oidFollower;
    if (!g_pVirtualMachine->StackPopObject(&oidFollower))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCParty* pParty = g_pAppManager->GetParty();
    int nApproval = 0;
    if (pParty != NULL)
    {
        nApproval = pParty->GetApproval(oidFollower);
    }
    if (!g_pVirtualMachine->StackPushInteger(nApproval))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065F020
int CVirtualMachineCommands::ExecuteCommandGetPlaceableAutoRemoveKey(int nCommandId, int nParameters)
{
    unsigned long oidObject;
    int bAutoRemoveKey = FALSE;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCPlaceable* pPlaceable = g_pAppManager->GetPlaceableById(oidObject);
    if (pPlaceable != NULL)
    {
        bAutoRemoveKey = pPlaceable->m_bAutoRemoveKey;
    }
    if (!g_pVirtualMachine->StackPushInteger(bAutoRemoveKey))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065F080
int CVirtualMachineCommands::ExecuteCommandGetPlaceableKeyRequired(int nCommandId, int nParameters)
{
    unsigned long oidObject;
    int bKeyRequired = FALSE;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCPlaceable* pPlaceable = g_pAppManager->GetPlaceableById(oidObject);
    if (pPlaceable != NULL)
    {
        bKeyRequired = pPlaceable->m_bKeyRequired;
    }
    if (!g_pVirtualMachine->StackPushInteger(bKeyRequired))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065F1C0
int CVirtualMachineCommands::ExecuteCommandGetPlaceablePickLockLevel(int nCommandId, int nParameters)
{
    unsigned long oidObject;
    int nPickLockLevel = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCPlaceable* pPlaceable = g_pAppManager->GetPlaceableById(oidObject);
    if (pPlaceable != NULL)
    {
        nPickLockLevel = pPlaceable->m_nPickLockLevel;
    }
    if (!g_pVirtualMachine->StackPushInteger(nPickLockLevel))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065F220
int CVirtualMachineCommands::ExecuteCommandGetPlaceableTreasureRank(int nCommandId, int nParameters)
{
    unsigned long oidObject;
    int nTreasureRank = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCPlaceable* pPlaceable = g_pAppManager->GetPlaceableById(oidObject);
    if (pPlaceable != NULL)
    {
        nTreasureRank = pPlaceable->m_nTreasureRank;
    }
    if (!g_pVirtualMachine->StackPushInteger(nTreasureRank))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065F280
int CVirtualMachineCommands::ExecuteCommandGetPlaceableTreasureCategory(int nCommandId, int nParameters)
{
    unsigned long oidObject;
    int nTreasureCategory = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCPlaceable* pPlaceable = g_pAppManager->GetPlaceableById(oidObject);
    if (pPlaceable != NULL)
    {
        nTreasureCategory = pPlaceable->m_nTreasureCategory;
    }
    if (!g_pVirtualMachine->StackPushInteger(nTreasureCategory))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065EF60
int CVirtualMachineCommands::ExecuteCommandGetPlaceableAction(int nCommandId, int nParameters)
{
    unsigned long oidObject;
    int nAction = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCPlaceable* pPlaceable = g_pAppManager->GetPlaceableById(oidObject);
    if (pPlaceable != NULL)
    {
        nAction = pPlaceable->m_nAction;
    }
    if (!g_pVirtualMachine->StackPushInteger(nAction))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065EFC0
int CVirtualMachineCommands::ExecuteCommandGetPlaceableBaseType(int nCommandId, int nParameters)
{
    unsigned long oidObject;
    int nBaseType = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCPlaceable* pPlaceable = g_pAppManager->GetPlaceableById(oidObject);
    if (pPlaceable != NULL)
    {
        nBaseType = pPlaceable->m_nBaseType;
    }
    if (!g_pVirtualMachine->StackPushInteger(nBaseType))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065F590
int CVirtualMachineCommands::ExecuteCommandGetPlaceableState(int nCommandId, int nParameters)
{
    unsigned long oidObject;
    int nState = -1;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCPlaceable* pPlaceable = g_pAppManager->GetPlaceableById(oidObject);
    if (pPlaceable != NULL)
    {
        nState = pPlaceable->m_nState;
    }
    if (!g_pVirtualMachine->StackPushInteger(nState))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00661430
int CVirtualMachineCommands::ExecuteCommandGetPackage(int nCommandId, int nParameters)
{
    unsigned long oidObject;
    int nPackage = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCCreature* pCreature = g_pAppManager->GetCreatureById(oidObject);
    if (pCreature != NULL)
    {
        nPackage = pCreature->m_nPackage;
    }
    if (!g_pVirtualMachine->StackPushInteger(nPackage))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00661490
int CVirtualMachineCommands::ExecuteCommandGetPackageAI(int nCommandId, int nParameters)
{
    unsigned long oidObject;
    int nPackageAI = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCCreature* pCreature = g_pAppManager->GetCreatureById(oidObject);
    if (pCreature != NULL)
    {
        nPackageAI = pCreature->m_nPackageAI;
    }
    if (!g_pVirtualMachine->StackPushInteger(nPackageAI))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065F3D0
int CVirtualMachineCommands::ExecuteCommandGetCreatureBodyBag(int nCommandId, int nParameters)
{
    unsigned long oidObject;
    unsigned long oidBodyBag = VM_OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCCreature* pCreature = g_pAppManager->GetCreatureById(oidObject);
    if (pCreature != NULL)
    {
        oidBodyBag = pCreature->m_nLinkedPlaceableId;
    }
    if (!g_pVirtualMachine->StackPushObject(oidBodyBag))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065EC30
int CVirtualMachineCommands::ExecuteCommandSetFollowPartyLeader(int nCommandId, int nParameters)
{
    unsigned long oidFollower = VM_OBJECT_INVALID;
    int nValue = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidFollower))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCPlayer* pPlayer = g_pAppManager->m_pPlayer;
    if (pPlayer != NULL && pPlayer->m_pParty != NULL)
    {
        pPlayer->m_pParty->SetTrackedHostile(oidFollower, nValue != 0);
    }
    return VM_SUCCESS;
}

// PC 0x0065EBC0
int CVirtualMachineCommands::ExecuteCommandGetFollowPartyLeader(int nCommandId, int nParameters)
{
    unsigned long oidFollower = VM_OBJECT_INVALID;
    int nResult = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidFollower))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCPlayer* pPlayer = g_pAppManager->m_pPlayer;
    if (pPlayer != NULL && pPlayer->m_pParty != NULL)
    {
        nResult = pPlayer->m_pParty->IsTrackedHostile(oidFollower);
    }
    if (!g_pVirtualMachine->StackPushInteger(nResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065EAD0
int CVirtualMachineCommands::ExecuteCommandIsFollowerLocked(int nCommandId, int nParameters)
{
    unsigned long oidFollower = VM_OBJECT_INVALID;
    int nResult = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidFollower))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCPlayer* pPlayer = g_pAppManager->m_pPlayer;
    if (pPlayer != NULL && pPlayer->m_pParty != NULL)
    {
        nResult = pPlayer->m_pParty->IsTracked(oidFollower);
    }
    if (!g_pVirtualMachine->StackPushInteger(nResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065E9E0
int CVirtualMachineCommands::ExecuteCommandGetFollowerSubState(int nCommandId, int nParameters)
{
    unsigned long oidFollower = VM_OBJECT_INVALID;
    int nResult = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidFollower))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCPlayer* pPlayer = g_pAppManager->m_pPlayer;
    if (pPlayer != NULL && pPlayer->m_pParty != NULL)
    {
        nResult = pPlayer->m_pParty->GetTrackedDistance(oidFollower);
    }
    if (!g_pVirtualMachine->StackPushInteger(nResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065E670
int CVirtualMachineCommands::ExecuteCommandGetFollowerState(int nCommandId, int nParameters)
{
    unsigned long oidFollower = VM_OBJECT_INVALID;
    int nResult = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidFollower))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCPlayer* pPlayer = g_pAppManager->m_pPlayer;
    if (pPlayer != NULL && pPlayer->m_pParty != NULL)
    {
        nResult = pPlayer->m_pParty->GetTrackedCreatureId(oidFollower);
    }
    if (!g_pVirtualMachine->StackPushInteger(nResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065EA50
int CVirtualMachineCommands::ExecuteCommandSetFollowerSubState(int nCommandId, int nParameters)
{
    unsigned long oidFollower = VM_OBJECT_INVALID;
    int nValue = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidFollower))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCPlayer* pPlayer = g_pAppManager->m_pPlayer;
    if (pPlayer != NULL && pPlayer->m_pParty != NULL)
    {
        pPlayer->m_pParty->SetTrackedDistance(oidFollower, nValue);
    }
    return VM_SUCCESS;
}

// PC 0x00660CF0
int CVirtualMachineCommands::ExecuteCommandIsFollower(int nCommandId, int nParameters)
{
    int bFollower = FALSE;
    unsigned long oidFollower;
    if (!g_pVirtualMachine->StackPopObject(&oidFollower))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCPlayer* pPlayer = g_pAppManager->m_pPlayer;
    if (pPlayer != NULL && pPlayer->m_pParty != NULL)
    {
        bFollower = pPlayer->m_pParty->IsMember(oidFollower);
    }
    if (!g_pVirtualMachine->StackPushInteger(bFollower))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00661370
int CVirtualMachineCommands::ExecuteCommandAddNonPartyFollower(int nCommandId, int nParameters)
{
    unsigned long oidFollower = VM_OBJECT_INVALID;
    int bAdded = FALSE;
    if (!g_pVirtualMachine->StackPopObject(&oidFollower))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCParty* pParty = g_pAppManager->GetParty();
    if (pParty != NULL)
    {
        bAdded = pParty->AddNonPartyMember(oidFollower);
    }
    if (!g_pVirtualMachine->StackPushInteger(bAdded))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065A590
int CVirtualMachineCommands::ExecuteCommandGetCreatureRacialType(int nCommandId, int nParameters)
{
    int nRacialType = -1;
    unsigned long oidCreature;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppManager->GetGameObjectById(oidCreature);
    if (pObject != NULL)
    {
        CCCreature* pCreature = pObject->AsCreature();
        if (pCreature != NULL)
        {
            nRacialType = pCreature->GetRacialType();
        }
    }
    if (!g_pVirtualMachine->StackPushInteger(nRacialType))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00659470
int CVirtualMachineCommands::ExecuteCommandGetObjectType(int nCommandId, int nParameters)
{
    unsigned long oidObject = VM_OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    int nObjectType = 0;
    CGameObject* pObject = g_pAppManager->GetGameObjectById(oidObject);
    if (pObject != NULL)
    {
        nObjectType = 1 << (pObject->m_nObjectType - 1);
    }
    if (!g_pVirtualMachine->StackPushInteger(nObjectType))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00659B70
int CVirtualMachineCommands::ExecuteCommandSetPlot(int nCommandId, int nParameters)
{
    unsigned long oidObject;
    int bPlot;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&bPlot))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCObject* pObject = g_pAppManager->GetObjectById(oidObject);
    if (pObject != NULL)
    {
        pObject->SetPlot(bPlot != 0);
    }
    return VM_SUCCESS;
}

// PC 0x00663E90
int CVirtualMachineCommands::ExecuteCommandSetPlotGiver(int nCommandId, int nParameters)
{
    unsigned long oidObject;
    int bPlotGiver;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&bPlotGiver))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCObject* pObject = g_pAppManager->GetObjectById(oidObject);
    if (pObject != NULL)
    {
        pObject->SetPlotGiver(bPlotGiver != 0);
    }
    return VM_SUCCESS;
}

// PC 0x00666550
int CVirtualMachineCommands::ExecuteCommandIsMoving(int nCommandId, int nParameters)
{
    unsigned long oidCreature = VM_OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    BOOL bMoving = FALSE;
    CCCreature* pCreature = g_pAppManager->GetCreatureById(oidCreature);
    if (pCreature != NULL)
    {
        bMoving = pCreature->m_bMoving != 0;
    }
    if (!g_pVirtualMachine->StackPushInteger(bMoving))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}
