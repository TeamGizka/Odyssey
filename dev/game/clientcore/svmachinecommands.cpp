#include <math.h>

#include "svmachinecommands.h"
#include "../Shared/Utilities.h"
#include "../Shared/Synchronization/CriticalSection.h"
#include "../Shared/BaseClasses/ECRandInternal.h"

// PC 0x0064DF50
int CClientVirtualMachineCommands::ExecuteCommandPrintInteger(int nCommandId, int nParameters)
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
int CClientVirtualMachineCommands::ExecuteCommandPrintString(int nCommandId, int nParameters)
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
int CClientVirtualMachineCommands::ExecuteCommandPrintObject(int nCommandId, int nParameters)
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
int CClientVirtualMachineCommands::ExecuteCommandPrintVector(int nCommandId, int nParameters)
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
int CClientVirtualMachineCommands::ExecuteCommandGetLowResTimer(int nCommandId, int nParameters)
{
    if (!g_pVirtualMachine->StackPushInteger(ECBase::GetTickCount()))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064EAB0
int CClientVirtualMachineCommands::ExecuteCommandRandom(int nCommandId, int nParameters)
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
int CClientVirtualMachineCommands::ExecuteCommandAbs(int nCommandId, int nParameters)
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
int CClientVirtualMachineCommands::ExecuteCommandFabs(int nCommandId, int nParameters)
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
int CClientVirtualMachineCommands::ExecuteCommandCos(int nCommandId, int nParameters)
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
int CClientVirtualMachineCommands::ExecuteCommandSin(int nCommandId, int nParameters)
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
int CClientVirtualMachineCommands::ExecuteCommandTan(int nCommandId, int nParameters)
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
int CClientVirtualMachineCommands::ExecuteCommandAcos(int nCommandId, int nParameters)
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
int CClientVirtualMachineCommands::ExecuteCommandAsin(int nCommandId, int nParameters)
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
int CClientVirtualMachineCommands::ExecuteCommandAtan(int nCommandId, int nParameters)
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
int CClientVirtualMachineCommands::ExecuteCommandLog(int nCommandId, int nParameters)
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
int CClientVirtualMachineCommands::ExecuteCommandSqrt(int nCommandId, int nParameters)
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
int CClientVirtualMachineCommands::ExecuteCommandIsVectorEmpty(int nCommandId, int nParameters)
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
int CClientVirtualMachineCommands::ExecuteCommandVector(int nCommandId, int nParameters)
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
int CClientVirtualMachineCommands::ExecuteCommandGetVectorMagnitude(int nCommandId, int nParameters)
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
int CClientVirtualMachineCommands::ExecuteCommandIntToFloat(int nCommandId, int nParameters)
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
int CClientVirtualMachineCommands::ExecuteCommandFloatToInt(int nCommandId, int nParameters)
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
int CClientVirtualMachineCommands::ExecuteCommandFeetToMeters(int nCommandId, int nParameters)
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
int CClientVirtualMachineCommands::ExecuteCommandYardsToMeters(int nCommandId, int nParameters)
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
int CClientVirtualMachineCommands::ExecuteCommandPrintToLogAndFlush(int nCommandId, int nParameters)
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
int CClientVirtualMachineCommands::ExecuteCommandPow(int nCommandId, int nParameters)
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
int CClientVirtualMachineCommands::ExecuteCommandGetVectorNormalize(int nCommandId, int nParameters)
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
int CClientVirtualMachineCommands::ExecuteCommandAngleToVector(int nCommandId, int nParameters)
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
int CClientVirtualMachineCommands::ExecuteCommandVectorToAngle(int nCommandId, int nParameters)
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
int CClientVirtualMachineCommands::ExecuteCommandIntToString(int nCommandId, int nParameters)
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
int CClientVirtualMachineCommands::ExecuteCommandHexStringToInt(int nCommandId, int nParameters)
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
int CClientVirtualMachineCommands::ExecuteCommandStringToFloat(int nCommandId, int nParameters)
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
int CClientVirtualMachineCommands::ExecuteCommandObjectToString(int nCommandId, int nParameters)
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
int CClientVirtualMachineCommands::ExecuteCommandVectorToString(int nCommandId, int nParameters)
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
int CClientVirtualMachineCommands::ExecuteCommandStringToVector(int nCommandId, int nParameters)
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
int CClientVirtualMachineCommands::ExecuteCommandIntToHexString(int nCommandId, int nParameters)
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
int CClientVirtualMachineCommands::ExecuteCommandIntToChar(int nCommandId, int nParameters)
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
int CClientVirtualMachineCommands::ExecuteCommandStringUpperCase(int nCommandId, int nParameters)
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
int CClientVirtualMachineCommands::ExecuteCommandStringLowerCase(int nCommandId, int nParameters)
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
int CClientVirtualMachineCommands::ExecuteCommandStringRight(int nCommandId, int nParameters)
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
int CClientVirtualMachineCommands::ExecuteCommandStringLeft(int nCommandId, int nParameters)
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
int CClientVirtualMachineCommands::ExecuteCommandInsertString(int nCommandId, int nParameters)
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
int CClientVirtualMachineCommands::ExecuteCommandSubString(int nCommandId, int nParameters)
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
int CClientVirtualMachineCommands::ExecuteCommandFindSubString(int nCommandId, int nParameters)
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
int CClientVirtualMachineCommands::ExecuteCommandGetStringByStringId(int nCommandId, int nParameters)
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
