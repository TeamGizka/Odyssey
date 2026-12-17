#include <math.h>

#include "svmachinecommands.h"
#include "../Shared/Utilities.h"
#include "../Shared/Synchronization/CriticalSection.h"
#include "../Shared/BaseClasses/ECRandInternal.h"
#include "coptions.h"
#include "sscriptevent.h"
#include "carea.h"
#include "cclientexoapp.h"
#include "ccreature.h"
#include "cobject.h"
#include "cparty.h"
#include "rules.h"
#include "m2da.h"
#include "Store.h"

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

// PC 0x0065DBD0
int CVirtualMachineCommands::ExecuteCommandGetConversationEntryParameter(int nCommandId, int nParameters)
{
    int nParameter = g_pAppManager->m_nConversationEntryParameter;
    if (!g_pVirtualMachine->StackPushInteger(nParameter))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00654D10
int CVirtualMachineCommands::ExecuteCommandDebugSpawnScriptDebugger(int nCommandId, int nParameters)
{
    CCModule* pModule = g_pAppManager->GetModule();
    if (pModule != NULL && pModule->m_bScriptDebuggerEnabled)
    {
        g_pVirtualMachine->SetDebugGUIFlag(TRUE);
    }
    return VM_SUCCESS;
}

// PC 0x0065DC00
int CVirtualMachineCommands::ExecuteCommandDialogIsAmbient(int nCommandId, int nParameters)
{
    bool bAmbient = g_pAppManager->m_bConversationAmbient;
    if (!g_pVirtualMachine->StackPushInteger(bAmbient != 0))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x006636B0
int CVirtualMachineCommands::ExecuteCommandGetPartyPickerGUIStatus(int nCommandId, int nParameters)
{
    CCParty* pParty = g_pAppManager->GetParty();
    if (!g_pVirtualMachine->StackPushInteger(pParty->m_attrPartyPickerGUIStatus.GetValue()))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00662F00
int CVirtualMachineCommands::ExecuteCommandGetMaxLevel(int nCommandId, int nParameters)
{
    int nMaxLevel = 0;
    CCParty* pParty = g_pAppManager->GetParty();
    if (pParty != NULL)
    {
        nMaxLevel = pParty->m_nMaxLevel;
    }
    if (!g_pVirtualMachine->StackPushInteger(nMaxLevel))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00666300
int CVirtualMachineCommands::ExecuteCommandGetAutoLevelFollowers(int nCommandId, int nParameters)
{
    CCParty* pParty = g_pAppManager->GetParty();
    if (!g_pVirtualMachine->StackPushInteger(pParty->m_attrAutoLevelDefault.GetValue()))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00660AA0
int CVirtualMachineCommands::ExecuteCommandGetHero(int nCommandId, int nParameters)
{
    unsigned long oidHero = VM_OBJECT_INVALID;
    CCParty* pParty = g_pAppManager->GetParty();
    if (pParty != NULL)
    {
        oidHero = pParty->GetHero();
    }
    if (!g_pVirtualMachine->StackPushObject(oidHero))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00669850
int CVirtualMachineCommands::ExecuteCommandGetModule(int nCommandId, int nParameters)
{
    unsigned long oidModule = VM_OBJECT_INVALID;
    CCModule* pModule = g_pAppManager->GetModule();
    if (pModule != NULL)
    {
        oidModule = pModule->m_idSelf.GetValue();
    }
    if (!g_pVirtualMachine->StackPushObject(oidModule))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00660AE0
int CVirtualMachineCommands::ExecuteCommandGetMainControlled(int nCommandId, int nParameters)
{
    CCPlayer* pPlayer = g_pAppManager->m_pPlayer;
    unsigned long oidControlled = VM_OBJECT_INVALID;
    if (pPlayer != NULL && pPlayer->m_pParty != NULL)
    {
        oidControlled = g_pAppManager->GetPlayerCreatureId();
    }
    if (!g_pVirtualMachine->StackPushObject(oidControlled))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065A870
int CVirtualMachineCommands::ExecuteCommandClearPerceptionList(int nCommandId, int nParameters)
{
    unsigned long oidPerceiver;
    if (!g_pVirtualMachine->StackPopObject(&oidPerceiver))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCCreature* pCreature = g_pAppManager->GetCreatureById(oidPerceiver);
    if (pCreature != NULL)
    {
        pCreature->ClearPerceptionList();
    }
    return VM_SUCCESS;
}

// PC 0x0066AC20
int CVirtualMachineCommands::ExecuteCommandGetPartyLeader(int nCommandId, int nParameters)
{
    unsigned long oidLeader = VM_OBJECT_INVALID;
    CCParty* pParty = g_pAppManager->GetParty();
    if (pParty != NULL)
    {
        oidLeader = pParty->m_attrLeader.GetValue();
    }
    if (!g_pVirtualMachine->StackPushObject(oidLeader))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065BBE0
int CVirtualMachineCommands::ExecuteCommandResetReaction(int nCommandId, int nParameters)
{
    unsigned long oidObject;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCObject* pObject = g_pAppManager->GetObjectById(oidObject);
    if (pObject != NULL)
    {
        pObject->m_bGroupOverridden = 0;
        pObject->m_bGroupForceHostile = 0;
    }
    return VM_SUCCESS;
}

// PC 0x00666400
int CVirtualMachineCommands::ExecuteCommandEndHeartbeat(int nCommandId, int nParameters)
{
    unsigned long oidCreature = VM_OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCCreature* pCreature = g_pAppManager->GetCreatureById(oidCreature);
    if (pCreature != NULL)
    {
        pCreature->EndHeartbeat();
    }
    return VM_SUCCESS;
}

// PC 0x00663660
int CVirtualMachineCommands::ExecuteCommandSetPartyPickerGUIStatus(int nCommandId, int nParameters)
{
    int nStatus = 0;
    if (!g_pVirtualMachine->StackPopInteger(&nStatus))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCParty* pParty = g_pAppManager->GetParty();
    pParty->m_attrPartyPickerGUIStatus = nStatus;
    return VM_SUCCESS;
}

// PC 0x006613E0
int CVirtualMachineCommands::ExecuteCommandRemoveNonPartyFollower(int nCommandId, int nParameters)
{
    unsigned long oidFollower = VM_OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopObject(&oidFollower))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCParty* pParty = g_pAppManager->GetParty();
    if (pParty != NULL)
    {
        pParty->RemoveNonPartyMember(oidFollower);
    }
    return VM_SUCCESS;
}

// PC 0x00661320
int CVirtualMachineCommands::ExecuteCommandSetPartyLeader(int nCommandId, int nParameters)
{
    unsigned long oidLeader = VM_OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopObject(&oidLeader))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCParty* pParty = g_pAppManager->GetParty();
    if (pParty != NULL)
    {
        pParty->SetLeader(oidLeader);
    }
    return VM_SUCCESS;
}

// PC 0x00651B90
int CVirtualMachineCommands::ExecuteCommandDEBUG_SetCursorPosition(int nCommandId, int nParameters)
{
    int nX = 0;
    int nY = 0;
    if (!g_pVirtualMachine->StackPopInteger(&nX))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nY))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065D770
int CVirtualMachineCommands::ExecuteCommandGetItemHeraldry(int nCommandId, int nParameters)
{
    unsigned long oidItem;
    if (!g_pVirtualMachine->StackPopObject(&oidItem))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    int nHeraldry = 0;
    CCItem* pItem = g_pAppManager->GetItemById(oidItem);
    if (pItem != NULL)
    {
        nHeraldry = pItem->m_nHeraldry;
    }
    if (!g_pVirtualMachine->StackPushInteger(nHeraldry))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065BAA0
int CVirtualMachineCommands::ExecuteCommandGetGroupId(int nCommandId, int nParameters)
{
    unsigned long oidObject;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    int nGroupId = -1;
    CCObject* pObject = g_pAppManager->GetObjectById(oidObject);
    if (pObject != NULL)
    {
        nGroupId = pObject->m_nGroupId;
    }
    if (!g_pVirtualMachine->StackPushInteger(nGroupId))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00659DE0
int CVirtualMachineCommands::ExecuteCommandGetAILevel(int nCommandId, int nParameters)
{
    unsigned long oidObject;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    int nAILevel = -1;
    CCObject* pObject = g_pAppManager->GetObjectById(oidObject);
    if (pObject != NULL)
    {
        nAILevel = pObject->m_nAILevel;
    }
    if (!g_pVirtualMachine->StackPushInteger(nAILevel))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00666AB0
int CVirtualMachineCommands::ExecuteCommandSetRoamRadius(int nCommandId, int nParameters)
{
    unsigned long oidCreature;
    float fRadius;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopFloat(&fRadius))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCCreature* pCreature = g_pAppManager->GetCreatureById(oidCreature);
    if (pCreature != NULL)
    {
        pCreature->m_fRoamRadius = fRadius;
    }
    return VM_SUCCESS;
}

// PC 0x00665DF0
int CVirtualMachineCommands::ExecuteCommandRestorePartyInventory(int nCommandId, int nParameters)
{
    unsigned long oidPlaceable = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidPlaceable))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCParty* pParty = g_pAppManager->GetParty();
    CCPlaceable* pPlaceable = g_pAppManager->GetPlaceableById(oidPlaceable);
    if (pParty != NULL && pPlaceable != NULL)
    {
        pParty->RetrievePartyItems(pPlaceable);
    }
    return VM_SUCCESS;
}

// PC 0x00665CF0
int CVirtualMachineCommands::ExecuteCommandStorePartyInventory(int nCommandId, int nParameters)
{
    unsigned long oidPlaceable = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidPlaceable))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCParty* pParty = g_pAppManager->GetParty();
    CCPlaceable* pPlaceable = g_pAppManager->GetPlaceableById(oidPlaceable);
    if (pParty != NULL && pPlaceable != NULL)
    {
        pParty->StorePartyItems(pPlaceable);
    }
    return VM_SUCCESS;
}

// PC 0x0065C0B0
int CVirtualMachineCommands::ExecuteCommandSetCommandResult(int nCommandId, int nParameters)
{
    unsigned long oidObject;
    int nResult;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nResult))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCObject* pObject = g_pAppManager->GetObjectById(oidObject);
    if (pObject != NULL)
    {
        pObject->m_nCommandResult = nResult;
    }
    return VM_SUCCESS;
}

// PC 0x0065F430
int CVirtualMachineCommands::ExecuteCommandGetCreatureTreasureCategory(int nCommandId, int nParameters)
{
    unsigned long oidCreature;
    int nTreasureCategory = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCCreature* pCreature = g_pAppManager->GetCreatureById(oidCreature);
    if (pCreature != NULL)
    {
        nTreasureCategory = pCreature->m_nTreasureCategory;
    }
    if (!g_pVirtualMachine->StackPushInteger(nTreasureCategory))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00659A50
int CVirtualMachineCommands::ExecuteCommandIsDestroyable(int nCommandId, int nParameters)
{
    unsigned long oidObject;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    bool bDestroyable = false;
    CCObject* pObject = g_pAppManager->GetObjectById(oidObject);
    if (pObject != NULL)
    {
        bDestroyable = pObject->m_bDestroyOnRemove;
    }
    if (!g_pVirtualMachine->StackPushInteger(bDestroyable))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065EE00
int CVirtualMachineCommands::ExecuteCommandGetMapPinState(int nCommandId, int nParameters)
{
    unsigned long oidMapPin;
    int nState = -1;
    if (!g_pVirtualMachine->StackPopObject(&oidMapPin))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCWayPoint* pWayPoint = g_pAppManager->GetWayPointById(oidMapPin);
    if (pWayPoint != NULL)
    {
        nState = pWayPoint->m_bMapNoteEnabled;
    }
    if (!g_pVirtualMachine->StackPushInteger(nState))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065CCC0
int CVirtualMachineCommands::ExecuteCommandSwitchWeaponSet(int nCommandId, int nParameters)
{
    unsigned long oidCreature;
    int nWeaponSet;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nWeaponSet))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCCreature* pCreature = g_pAppManager->GetCreatureById(oidCreature);
    if (pCreature != NULL)
    {
        pCreature->SwitchWeaponSet(nWeaponSet);
    }
    return VM_SUCCESS;
}

// PC 0x00659AB0
int CVirtualMachineCommands::ExecuteCommandSetDestroyable(int nCommandId, int nParameters)
{
    unsigned long oidObject;
    int bDestroyable;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&bDestroyable))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCObject* pObject = g_pAppManager->GetObjectById(oidObject);
    if (pObject != NULL)
    {
        pObject->m_bDestroyOnRemove = bDestroyable != 0;
    }
    return VM_SUCCESS;
}

// PC 0x00660FF0
int CVirtualMachineCommands::ExecuteCommandSetControllable(int nCommandId, int nParameters)
{
    unsigned long oidFollower;
    int bControllable;
    if (!g_pVirtualMachine->StackPopObject(&oidFollower))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&bControllable))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCCreature* pCreature = g_pAppManager->GetCreatureById(oidFollower);
    if (pCreature != NULL)
    {
        pCreature->SetControllable(bControllable != 0);
    }
    return VM_SUCCESS;
}

// PC 0x0065BB00
int CVirtualMachineCommands::ExecuteCommandSetGroupId(int nCommandId, int nParameters)
{
    unsigned long oidObject;
    int nGroupId;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nGroupId))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCObject* pObject = g_pAppManager->GetObjectById(oidObject);
    if (pObject != NULL)
    {
        pObject->SetGroupId(nGroupId);
    }
    return VM_SUCCESS;
}

// PC 0x006599E0
int CVirtualMachineCommands::ExecuteCommandDestroyObject(int nCommandId, int nParameters)
{
    unsigned long oidObject;
    int nDelay;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nDelay))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCObject* pObject = g_pAppManager->GetObjectById(oidObject);
    if (pObject != NULL)
    {
        pObject->DestroyObject(nDelay);
    }
    return VM_SUCCESS;
}

// PC 0x0065A330
int CVirtualMachineCommands::ExecuteCommandSetMaxHealth(int nCommandId, int nParameters)
{
    unsigned long oidObject;
    int nHealth;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nHealth))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCObject* pObject = g_pAppManager->GetObjectById(oidObject);
    if (pObject != NULL)
    {
        pObject->ForceCurrentHealth((short)nHealth);
    }
    return VM_SUCCESS;
}

// PC 0x0065A250
int CVirtualMachineCommands::ExecuteCommandSetPlaceableHealth(int nCommandId, int nParameters)
{
    unsigned long oidPlaceable;
    int nHealth;
    if (!g_pVirtualMachine->StackPopObject(&oidPlaceable))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nHealth))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCObject* pObject = g_pAppManager->GetObjectById(oidPlaceable);
    if (pObject != NULL)
    {
        pObject->SetCurrentHealth((short)nHealth, true);
    }
    return VM_SUCCESS;
}

// PC 0x00661C00
int CVirtualMachineCommands::ExecuteCommandSetObjectAlwaysVisible(int nCommandId, int nParameters)
{
    unsigned long oidObject;
    int bAlwaysVisible = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&bAlwaysVisible))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCObject* pObject = g_pAppManager->GetObjectById(oidObject);
    if (pObject != NULL)
    {
        pObject->m_bActivating = bAlwaysVisible != 0;
    }
    return VM_SUCCESS;
}

// PC 0x0065DD60
int CVirtualMachineCommands::ExecuteCommandSetCombatState(int nCommandId, int nParameters)
{
    int nCombatState = 0;
    unsigned long oidCreature = VM_OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nCombatState))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCCreature* pCreature = g_pAppManager->GetCreatureById(oidCreature);
    if (pCreature != NULL)
    {
        pCreature->SetCombatState(nCombatState);
    }
    return VM_SUCCESS;
}

// PC 0x0065A2C0
int CVirtualMachineCommands::ExecuteCommandDeprecated_GetMaxHealth(int nCommandId, int nParameters)
{
    unsigned long oidObject;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    int nMaxHealth = -1;
    CCObject* pObject = g_pAppManager->GetObjectById(oidObject);
    if (pObject != NULL)
    {
        nMaxHealth = pObject->GetMaxHealth();
    }
    if (!g_pVirtualMachine->StackPushInteger(nMaxHealth))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065A1E0
int CVirtualMachineCommands::ExecuteCommandGetHealth(int nCommandId, int nParameters)
{
    unsigned long oidObject;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    int nHealth = -1;
    CCObject* pObject = g_pAppManager->GetObjectById(oidObject);
    if (pObject != NULL)
    {
        nHealth = pObject->GetCurrentHealth();
    }
    if (!g_pVirtualMachine->StackPushInteger(nHealth))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0066BD00
int CVirtualMachineCommands::ExecuteCommandGetItemValue(int nCommandId, int nParameters)
{
    unsigned long oidItem;
    int nValue = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidItem))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCItem* pItem = g_pAppManager->GetItemById(oidItem);
    if (pItem != NULL)
    {
        nValue = pItem->m_attrCost.GetValue();
    }
    if (!g_pVirtualMachine->StackPushInteger(nValue))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0066BDE0
int CVirtualMachineCommands::ExecuteCommandIsItemIndestructible(int nCommandId, int nParameters)
{
    unsigned long oidItem;
    int bIndestructible = FALSE;
    if (!g_pVirtualMachine->StackPopObject(&oidItem))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCItem* pItem = g_pAppManager->GetItemById(oidItem);
    if (pItem != NULL)
    {
        bIndestructible = pItem->m_attrIndestructible.GetValue();
    }
    if (!g_pVirtualMachine->StackPushInteger(bIndestructible))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0066BD70
int CVirtualMachineCommands::ExecuteCommandIsItemIrremovable(int nCommandId, int nParameters)
{
    unsigned long oidItem;
    int bIrremovable = FALSE;
    if (!g_pVirtualMachine->StackPopObject(&oidItem))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCItem* pItem = g_pAppManager->GetItemById(oidItem);
    if (pItem != NULL)
    {
        bIrremovable = pItem->m_attrIrremovable.GetValue();
    }
    if (!g_pVirtualMachine->StackPushInteger(bIrremovable))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00669370
int CVirtualMachineCommands::ExecuteCommandGetNameStrref(int nCommandId, int nParameters)
{
    unsigned long oidObject;
    int nStrRef = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCObject* pObject = g_pAppManager->GetObjectById(oidObject);
    if (pObject != NULL)
    {
        nStrRef = pObject->m_attrName.Get().m_nStrRef;
    }
    if (!g_pVirtualMachine->StackPushInteger(nStrRef))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00664640
int CVirtualMachineCommands::ExecuteCommandGetCombatantType(int nCommandId, int nParameters)
{
    unsigned long oidCreature = VM_OBJECT_INVALID;
    int nCombatant = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCCreature* pCreature = g_pAppManager->GetCreatureById(oidCreature);
    if (pCreature != NULL)
    {
        nCombatant = pCreature->m_nCombatant;
    }
    if (!g_pVirtualMachine->StackPushInteger(nCombatant))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00659BE0
int CVirtualMachineCommands::ExecuteCommandIsImmortal(int nCommandId, int nParameters)
{
    unsigned long oidObject;
    int bImmortal = FALSE;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCObject* pObject = g_pAppManager->GetObjectById(oidObject);
    if (pObject != NULL)
    {
        bImmortal = pObject->IsImmortal();
    }
    if (!g_pVirtualMachine->StackPushInteger(bImmortal))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065E2C0
int CVirtualMachineCommands::ExecuteCommandGetBaseItemType(int nCommandId, int nParameters)
{
    unsigned long oidItem = VM_OBJECT_INVALID;
    int nBaseItem = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidItem))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCItem* pItem = g_pAppManager->GetItemById(oidItem);
    if (pItem != NULL)
    {
        nBaseItem = pItem->m_nBaseItem;
    }
    if (!g_pVirtualMachine->StackPushInteger(nBaseItem))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065BCD0
int CVirtualMachineCommands::ExecuteCommandGetTeamId(int nCommandId, int nParameters)
{
    unsigned long oidObject = VM_OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCObject* pObject = g_pAppManager->GetObjectById(oidObject);
    int nTeamId = -1;
    if (pObject != NULL)
    {
        nTeamId = pObject->m_nTeamId;
    }
    if (!g_pVirtualMachine->StackPushInteger(nTeamId))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065DDD0
int CVirtualMachineCommands::ExecuteCommandGetCombatState(int nCommandId, int nParameters)
{
    int nCombatState = 0;
    unsigned long oidCreature = VM_OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCCreature* pCreature = g_pAppManager->GetCreatureById(oidCreature);
    if (pCreature != NULL)
    {
        nCombatState = pCreature->m_pCombatController->m_nCombatState;
    }
    if (!g_pVirtualMachine->StackPushInteger(nCombatState))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0066BB30
int CVirtualMachineCommands::ExecuteCommandGetCreatureRank(int nCommandId, int nParameters)
{
    unsigned long oidCreature = VM_OBJECT_INVALID;
    int nRank = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCCreature* pCreature = g_pAppManager->GetCreatureById(oidCreature);
    if (pCreature != NULL)
    {
        nRank = pCreature->m_attrRank.GetValue();
    }
    if (!g_pVirtualMachine->StackPushInteger(nRank))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0066A060
int CVirtualMachineCommands::ExecuteCommandGetItemMaterialProgression(int nCommandId, int nParameters)
{
    unsigned long oidItem = VM_OBJECT_INVALID;
    int nMaterialProgression = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidItem))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCItem* pItem = g_pAppManager->GetItemById(oidItem);
    if (pItem != NULL)
    {
        nMaterialProgression = pItem->m_attrMaterialProgression.GetValue();
    }
    if (!g_pVirtualMachine->StackPushInteger(nMaterialProgression))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00669F20
int CVirtualMachineCommands::ExecuteCommandGetItemMaterialType(int nCommandId, int nParameters)
{
    unsigned long oidItem = VM_OBJECT_INVALID;
    int nMaterialType = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidItem))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCItem* pItem = g_pAppManager->GetItemById(oidItem);
    if (pItem != NULL)
    {
        nMaterialType = pItem->m_attrMaterialType.GetValue();
    }
    if (!g_pVirtualMachine->StackPushInteger(nMaterialType))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0066B8A0
int CVirtualMachineCommands::ExecuteCommandGetCanLevelUp(int nCommandId, int nParameters)
{
    unsigned long oidCreature;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    int bCanLevelUp = FALSE;
    CCCreature* pCreature = g_pAppManager->GetCreatureById(oidCreature);
    if (pCreature != NULL)
    {
        bCanLevelUp = pCreature->m_attrCanLevelUp.GetValue();
    }
    if (!g_pVirtualMachine->StackPushInteger(bCanLevelUp))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065E610
int CVirtualMachineCommands::ExecuteCommandGetPartySize(int nCommandId, int nParameters)
{
    unsigned long oidPlayer;
    int nPartySize = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidPlayer))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCPlayer* pPlayer = g_pAppManager->m_pPlayer;
    if (pPlayer != NULL && pPlayer->m_pParty != NULL)
    {
        nPartySize = pPlayer->m_pParty->GetPartySize();
    }
    if (!g_pVirtualMachine->StackPushInteger(nPartySize))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x006611F0
int CVirtualMachineCommands::ExecuteCommandSetFollowerApprovalEnabled(int nCommandId, int nParameters)
{
    unsigned long oidFollower;
    int bEnabled;
    if (!g_pVirtualMachine->StackPopObject(&oidFollower))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&bEnabled))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCParty* pParty = g_pAppManager->GetParty();
    if (pParty != NULL)
    {
        pParty->SetApprovalTracked(oidFollower, bEnabled != 0);
    }
    return VM_SUCCESS;
}

// PC 0x0065BB70
int CVirtualMachineCommands::ExecuteCommandSetReactionOverride(int nCommandId, int nParameters)
{
    unsigned long oidObject;
    int bHostile;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&bHostile))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCObject* pObject = g_pAppManager->GetObjectById(oidObject);
    if (pObject != NULL)
    {
        pObject->m_bGroupOverridden = TRUE;
        pObject->m_bGroupForceHostile = bHostile;
    }
    return VM_SUCCESS;
}

// PC 0x00654AE0
int CVirtualMachineCommands::ExecuteCommandGetM2DAColumns(int nCommandId, int nParameters)
{
    int n2DA = -1;
    int nColumns = 0;
    if (!g_pVirtualMachine->StackPopInteger(&n2DA))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
    C2DASource* p2DA = p2DArrays->Get2DA(n2DA);
    if (p2DA != NULL)
    {
        nColumns = p2DA->GetColumnCount();
    }
    if (!g_pVirtualMachine->StackPushInteger(nColumns))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065A400
int CVirtualMachineCommands::ExecuteCommandGetCreatureGender(int nCommandId, int nParameters)
{
    unsigned long oidCreature;
    int nGender = -1;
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
            nGender = pCreature->m_pAppearance->m_nBodyType;
        }
    }
    if (!g_pVirtualMachine->StackPushInteger(nGender))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00665C80
int CVirtualMachineCommands::ExecuteCommandSetCanChangeEquipment(int nCommandId, int nParameters)
{
    unsigned long oidCreature;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    int bCanChange = FALSE;
    if (!g_pVirtualMachine->StackPopInteger(&bCanChange))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCCreature* pCreature = g_pAppManager->GetCreatureById(oidCreature);
    if (pCreature != NULL)
    {
        pCreature->m_attrCanChangeEquipment = bCanChange != 0;
    }
    return VM_SUCCESS;
}

// PC 0x0065A9F0
int CVirtualMachineCommands::ExecuteCommandGetStoreMaxBuyPrice(int nCommandId, int nParameters)
{
    unsigned long oidStore;
    if (!g_pVirtualMachine->StackPopObject(&oidStore))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    int nMaxBuyPrice = -1;
    CCObject* pObject = g_pAppManager->GetObjectById(oidStore);
    if (pObject != NULL)
    {
        Store* pStore = pObject->AsStore();
        if (pStore != NULL)
        {
            nMaxBuyPrice = pStore->m_nMaxBuyPrice;
        }
    }
    if (!g_pVirtualMachine->StackPushInteger(nMaxBuyPrice))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065A980
int CVirtualMachineCommands::ExecuteCommandGetStoreMoney(int nCommandId, int nParameters)
{
    unsigned long oidStore;
    if (!g_pVirtualMachine->StackPopObject(&oidStore))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    int nMoney = -1;
    CCObject* pObject = g_pAppManager->GetObjectById(oidStore);
    if (pObject != NULL)
    {
        Store* pStore = pObject->AsStore();
        if (pStore != NULL)
        {
            nMoney = pStore->m_nStoreGold;
        }
    }
    if (!g_pVirtualMachine->StackPushInteger(nMoney))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065AB50
int CVirtualMachineCommands::ExecuteCommandGetStoreMarkUp(int nCommandId, int nParameters)
{
    unsigned long oidStore;
    if (!g_pVirtualMachine->StackPopObject(&oidStore))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    int nMarkUp = 100;
    CCObject* pObject = g_pAppManager->GetObjectById(oidStore);
    if (pObject != NULL)
    {
        Store* pStore = pObject->AsStore();
        if (pStore != NULL)
        {
            nMarkUp = pStore->m_nMaxBuyPrice;
        }
    }
    if (!g_pVirtualMachine->StackPushInteger(nMarkUp))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065AA60
int CVirtualMachineCommands::ExecuteCommandSetStoreMaxBuyPrice(int nCommandId, int nParameters)
{
    unsigned long oidStore;
    if (!g_pVirtualMachine->StackPopObject(&oidStore))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    int nMaxBuyPrice = -1;
    if (!g_pVirtualMachine->StackPopInteger(&nMaxBuyPrice))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCObject* pObject = g_pAppManager->GetObjectById(oidStore);
    if (pObject != NULL)
    {
        Store* pStore = pObject->AsStore();
        if (pStore != NULL)
        {
            pStore->m_nMaxBuyPrice = nMaxBuyPrice;
        }
    }
    return VM_SUCCESS;
}

// PC 0x0065ABC0
int CVirtualMachineCommands::ExecuteCommandSetStoreMarkDown(int nCommandId, int nParameters)
{
    unsigned long oidStore;
    if (!g_pVirtualMachine->StackPopObject(&oidStore))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    int nMarkDown = -1;
    if (!g_pVirtualMachine->StackPopInteger(&nMarkDown))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCObject* pObject = g_pAppManager->GetObjectById(oidStore);
    if (pObject != NULL)
    {
        Store* pStore = pObject->AsStore();
        if (pStore != NULL)
        {
            pStore->m_attrMarkDown = nMarkDown;
        }
    }
    return VM_SUCCESS;
}

// PC 0x0065AAD0
int CVirtualMachineCommands::ExecuteCommandSetStoreMarkUp(int nCommandId, int nParameters)
{
    unsigned long oidStore;
    if (!g_pVirtualMachine->StackPopObject(&oidStore))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    int nMarkUp = 100;
    if (!g_pVirtualMachine->StackPopInteger(&nMarkUp))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCObject* pObject = g_pAppManager->GetObjectById(oidStore);
    if (pObject != NULL)
    {
        Store* pStore = pObject->AsStore();
        if (pStore != NULL)
        {
            pStore->m_attrMarkUp = nMarkUp;
        }
    }
    return VM_SUCCESS;
}

// PC 0x0065E420
int CVirtualMachineCommands::ExecuteCommandEnableWeaponTrail(int nCommandId, int nParameters)
{
    unsigned long oidCreature = VM_OBJECT_INVALID;
    int bEnable = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&bEnable))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCCreature* pCreature = g_pAppManager->GetCreatureById(oidCreature);
    if (pCreature != NULL)
    {
        pCreature->EnableWeaponTrail(bEnable != 0);
    }
    return VM_SUCCESS;
}

// PC 0x00664520
int CVirtualMachineCommands::ExecuteCommandSetCreatureRank(int nCommandId, int nParameters)
{
    unsigned long oidCreature = VM_OBJECT_INVALID;
    int nRank = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nRank))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCCreature* pCreature = g_pAppManager->GetCreatureById(oidCreature);
    if (pCreature != NULL)
    {
        pCreature->m_attrRank = nRank;
    }
    return VM_SUCCESS;
}

// PC 0x0066A980
int CVirtualMachineCommands::ExecuteCommandGetCreatureMoney(int nCommandId, int nParameters)
{
    unsigned long oidCreature;
    int nMoney = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCCreature* pCreature = g_pAppManager->GetCreatureById(oidCreature);
    if (pCreature != NULL)
    {
        nMoney = pCreature->m_attrInventory.GetValue()->m_attrMoney.GetValue()->m_attrTotal.GetValue();
    }
    if (!g_pVirtualMachine->StackPushInteger(nMoney))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065EB40
int CVirtualMachineCommands::ExecuteCommandSetFollowerLocked(int nCommandId, int nParameters)
{
    unsigned long oidCreature = VM_OBJECT_INVALID;
    int bLocked = FALSE;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&bLocked))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCPlayer* pPlayer = g_pAppManager->m_pPlayer;
    if (pPlayer != NULL && pPlayer->m_pParty != NULL)
    {
        pPlayer->m_pParty->SetTracked(oidCreature, bLocked != 0);
    }
    return VM_SUCCESS;
}

// PC 0x00666380
int CVirtualMachineCommands::ExecuteCommandInitHeartbeat(int nCommandId, int nParameters)
{
    unsigned long oidCreature = VM_OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCCreature* pCreature = g_pAppManager->GetCreatureById(oidCreature);
    float fInterval = 0.0f;
    if (!g_pVirtualMachine->StackPopFloat(&fInterval))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (pCreature != NULL)
    {
        pCreature->InitHeartbeat(fInterval);
    }
    return VM_SUCCESS;
}

// PC 0x006665C0
int CVirtualMachineCommands::ExecuteCommandShowAsAllyOnMap(int nCommandId, int nParameters)
{
    unsigned long oidCreature = VM_OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCCreature* pCreature = g_pAppManager->GetCreatureById(oidCreature);
    int bEnable = FALSE;
    if (!g_pVirtualMachine->StackPopInteger(&bEnable))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (pCreature != NULL)
    {
        pCreature->m_attrShowAsAllyOnMap = bEnable != 0;
    }
    return VM_SUCCESS;
}

// PC 0x00661050
int CVirtualMachineCommands::ExecuteCommandSetPrimaryControlled(int nCommandId, int nParameters)
{
    unsigned long oidFollower;
    if (!g_pVirtualMachine->StackPopObject(&oidFollower))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCParty* pParty = g_pAppManager->GetParty();
    if (pParty != NULL)
    {
        CCCreature* pCreature = g_pAppManager->GetCreatureById(oidFollower);
        pCreature->SetControllable(true);
        if (pCreature != NULL && pCreature->m_bSelectable && !pCreature->IsControlLocked())
        {
            pParty->SelectCharacter(oidFollower, false, true);
        }
    }
    return VM_SUCCESS;
}

// PC 0x00665E50
int CVirtualMachineCommands::ExecuteCommandRestoreFollowerInventory(int nCommandId, int nParameters)
{
    unsigned long oidFollower = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidFollower))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    unsigned long oidPlaceable = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidPlaceable))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCParty* pParty = g_pAppManager->GetParty();
    CCCreature* pCreature = g_pAppManager->GetCreatureById(oidFollower);
    CCPlaceable* pPlaceable = g_pAppManager->GetPlaceableById(oidPlaceable);
    if (pParty != NULL && pCreature != NULL && pPlaceable != NULL)
    {
        pParty->RetrieveMemberEquipment(pCreature, pPlaceable);
    }
    return VM_SUCCESS;
}

// PC 0x00665D50
int CVirtualMachineCommands::ExecuteCommandStoreFollowerInventory(int nCommandId, int nParameters)
{
    unsigned long oidFollower = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidFollower))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    unsigned long oidTarget = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCParty* pParty = g_pAppManager->GetParty();
    CCCreature* pCreature = g_pAppManager->GetCreatureById(oidFollower);
    CCPlaceable* pPlaceable = g_pAppManager->GetPlaceableById(oidTarget);
    if (pParty != NULL && pCreature != NULL && pPlaceable != NULL)
    {
        pParty->StoreMemberEquipment(pCreature, pPlaceable);
    }
    return VM_SUCCESS;
}

// PC 0x0065BC30
int CVirtualMachineCommands::ExecuteCommandSetTeamId(int nCommandId, int nParameters)
{
    unsigned long oidObject = VM_OBJECT_INVALID;
    int nTeamId;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nTeamId))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCObject* pObject = g_pAppManager->GetObjectById(oidObject);
    if (pObject != NULL)
    {
        CCArea* pArea = pObject->GetArea();
        if (pArea != NULL)
        {
            pArea->RemoveObject(pObject, pObject->m_nTeamId);
            pArea->AddObject(pObject, nTeamId);
            pObject->m_nTeamId = nTeamId;
        }
    }
    return VM_SUCCESS;
}

// PC 0x006645A0
int CVirtualMachineCommands::ExecuteCommandGetCanDiePermanently(int nCommandId, int nParameters)
{
    unsigned long oidCreature = VM_OBJECT_INVALID;
    BOOL bCanDie = FALSE;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCCreature* pCreature = g_pAppManager->GetCreatureById(oidCreature);
    if (pCreature != NULL)
    {
        bCanDie = pCreature->m_bNoPermDeath == FALSE;
        if (bCanDie == TRUE)
        {
            CCPlayer* pPlayer = g_pAppManager->m_pPlayer;
            if (pPlayer != NULL && pPlayer->m_pParty != NULL)
            {
                bCanDie = pPlayer->m_pParty->IsPoolMember(oidCreature) == FALSE;
            }
        }
    }
    if (!g_pVirtualMachine->StackPushInteger(bCanDie))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00659D30
int CVirtualMachineCommands::ExecuteCommandSetAimLoopDuration(int nCommandId, int nParameters)
{
    unsigned long oidObject = VM_OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    float fDuration = 65505.0f;
    if (!g_pVirtualMachine->StackPopFloat(&fDuration))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    int nDuration = (int)(fDuration * 1000.0f);
    CCCreature* pCreature = g_pAppManager->GetCreatureById(oidObject);
    if (pCreature != NULL)
    {
        switch (nCommandId)
        {
        case VMCOMMAND_SETAIMLOOPDURATION:
            pCreature->m_pCombatController->m_nAimLoopDuration = nDuration;
            break;
        case VMCOMMAND_SETATTACKDURATION:
            pCreature->m_pCombatController->m_nAttackDuration = nDuration;
            break;
        }
    }
    return VM_SUCCESS;
}

// PC 0x0064E450
int CVirtualMachineCommands::ExecuteCommandWarning(int nCommandId, int nParameters)
{
    ECBase::ECString sWarning;
    if (!g_pVirtualMachine->StackPopString(&sWarning))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00655000
int CVirtualMachineCommands::ExecuteCommandGetAttackTarget(int nCommandId, int nParameters)
{
    unsigned long oidResult = VM_OBJECT_INVALID;
    unsigned long oidCreature = VM_OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCObject* pObject = g_pAppManager->GetObjectById(oidCreature);
    if (pObject != NULL)
    {
        if (nCommandId == VMCOMMAND_GETAREA)
        {
            oidResult = pObject->m_nAreaId;
        }
        CCCreature* pCreature = pObject->AsCreature();
        if (pCreature != NULL && nCommandId == VMCOMMAND_GETATTACKTARGET)
        {
            CombatController* pCombat = pCreature->m_pCombatController;
            if (pCombat != NULL)
            {
                oidResult = pCombat->m_nAttackTarget;
            }
        }
    }
    if (!g_pVirtualMachine->StackPushObject(oidResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00655400
int CVirtualMachineCommands::ExecuteCommandGetPosition(int nCommandId, int nParameters)
{
    Vector3 vPosition(0.0f, 0.0f, 0.0f);
    unsigned long oidTarget;
    if (!g_pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pGameObject = g_pAppManager->GetGameObjectById(oidTarget);
    if (pGameObject != NULL && pGameObject->AsObject() != NULL)
    {
        CCObject* pObject = pGameObject->AsObject();
        if (pObject != NULL && pObject->AsObject() != NULL)
        {
            vPosition = pObject->m_vPosition;
        }
    }
    if (!g_pVirtualMachine->StackPushVector(vPosition))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00655290
int CVirtualMachineCommands::ExecuteCommandGetOrientation(int nCommandId, int nParameters)
{
    Vector3 vOrientation(0.0f, 0.0f, 0.0f);
    unsigned long oidTarget;
    if (!g_pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pGameObject = g_pAppManager->GetGameObjectById(oidTarget);
    if (pGameObject != NULL && pGameObject->AsObject() != NULL)
    {
        CCObject* pObject = pGameObject->AsObject();
        if (pObject != NULL && pObject->AsObject() != NULL)
        {
            vOrientation = pObject->m_vOrientation;
        }
    }
    if (!g_pVirtualMachine->StackPushVector(vOrientation))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00655340
int CVirtualMachineCommands::ExecuteCommandSetOrientation(int nCommandId, int nParameters)
{
    Vector3 vOrientation(0.0f, 0.0f, 0.0f);
    unsigned long oidTarget;
    if (!g_pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopVector(&vOrientation))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pGameObject = g_pAppManager->GetGameObjectById(oidTarget);
    if (pGameObject != NULL && pGameObject->AsObject() != NULL)
    {
        CCObject* pObject = pGameObject->AsObject();
        if (pObject != NULL && pObject->AsObject() != NULL)
        {
            vOrientation = Vector3::Normalize(vOrientation);
            pObject->SetOrientation(vOrientation);
        }
    }
    return VM_SUCCESS;
}

// PC 0x0065B580
int CVirtualMachineCommands::ExecuteCommandSetLocationPosition(int nCommandId, int nParameters)
{
    Vector3 vPosition(0.0f, 0.0f, 0.0f);
    CScriptLocation* pLocation = NULL;
    if (!g_pVirtualMachine->StackPopEngineStructure(ENGINE_STRUCTURE_LOCATION, (void**)&pLocation))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopVector(&vPosition))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    pLocation->m_vPosition = vPosition;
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

// PC 0x0065B4D0
int CVirtualMachineCommands::ExecuteCommandGetPositionFromLocation(int nCommandId, int nParameters)
{
    Vector3 vPosition(0.0f, 0.0f, 0.0f);
    CScriptLocation* pLocation = NULL;
    if (!g_pVirtualMachine->StackPopEngineStructure(ENGINE_STRUCTURE_LOCATION, (void**)&pLocation))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    vPosition = Vector3(pLocation->m_vPosition.x, pLocation->m_vPosition.y, pLocation->m_vPosition.z);
    if (!g_pVirtualMachine->StackPushVector(vPosition))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    if (pLocation != NULL)
    {
        delete pLocation;
    }
    return VM_SUCCESS;
}

// PC 0x0065B7B0
int CVirtualMachineCommands::ExecuteCommandGetOrientationFromLocation(int nCommandId, int nParameters)
{
    Vector3 vOrientation(0.0f, 0.0f, 0.0f);
    CScriptLocation* pLocation = NULL;
    if (!g_pVirtualMachine->StackPopEngineStructure(ENGINE_STRUCTURE_LOCATION, (void**)&pLocation))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    vOrientation = Vector3(pLocation->m_vOrientation.x, pLocation->m_vOrientation.y, pLocation->m_vOrientation.z);
    if (!g_pVirtualMachine->StackPushVector(vOrientation))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    if (pLocation != NULL)
    {
        delete pLocation;
    }
    return VM_SUCCESS;
}

// PC 0x0065B860
int CVirtualMachineCommands::ExecuteCommandSetLocationOrientation(int nCommandId, int nParameters)
{
    Vector3 vOrientation(0.0f, 0.0f, 0.0f);
    CScriptLocation* pLocation = NULL;
    if (!g_pVirtualMachine->StackPopEngineStructure(ENGINE_STRUCTURE_LOCATION, (void**)&pLocation))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopVector(&vOrientation))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    vOrientation = Vector3::Normalize(vOrientation);
    pLocation->m_vOrientation = vOrientation;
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

// PC 0x006593C0
int CVirtualMachineCommands::ExecuteCommandIsObjectValid(int nCommandId, int nParameters)
{
    unsigned long oidObject;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    BOOL bValid = FALSE;
    CGameObject* pGameObject = g_pAppManager->GetGameObjectById(oidObject);
    if (pGameObject != NULL)
    {
        if (pGameObject->AsObject() != NULL)
        {
            bValid = pGameObject->AsObject() != NULL;
        }
        else if (pGameObject->m_nObjectType == C_OBJECT_TYPE_AREA)
        {
            bValid = pGameObject->AsArea() != NULL;
        }
        else if (pGameObject->m_nObjectType == C_OBJECT_TYPE_MODULE)
        {
            bValid = pGameObject->AsModule() != NULL;
        }
        else if (pGameObject->m_nObjectType == C_OBJECT_TYPE_MAPOBJECT)
        {
            bValid = pGameObject->AsMapObject() != NULL;
        }
        else if (pGameObject->m_nObjectType == C_OBJECT_TYPE_MAPLOCATION)
        {
            bValid = pGameObject->AsMapLocation() != NULL;
        }
    }
    if (!g_pVirtualMachine->StackPushInteger(bValid))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065D6D0
int CVirtualMachineCommands::ExecuteCommandGetAppearanceType(int nCommandId, int nParameters)
{
    unsigned long oidCreature;
    int nAppearanceType = -1;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pGameObject = g_pAppManager->GetGameObjectById(oidCreature);
    if (pGameObject != NULL)
    {
        int nObjectType = pGameObject->m_nObjectType;
        switch (nObjectType)
        {
        case C_OBJECT_TYPE_PLACEABLE:
            {
                CCPlaceable* pPlaceable = pGameObject->AsPlaceable();
                if (pPlaceable != NULL)
                {
                    nAppearanceType = pPlaceable->m_nAppearanceType;
                }
            }
            break;
        case C_OBJECT_TYPE_CREATURE:
            {
                CCCreature* pCreature = pGameObject->AsCreature();
                if (pCreature != NULL && pCreature->m_pAppearance != NULL)
                {
                    nAppearanceType = pCreature->m_pAppearance->m_nAppearanceType;
                }
            }
            break;
        }
    }
    if (!g_pVirtualMachine->StackPushInteger(nAppearanceType))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00657CC0
int CVirtualMachineCommands::ExecuteCommandGetStringLength(int nCommandId, int nParameters)
{
    ECBase::ECString sString;
    if (!g_pVirtualMachine->StackPopString(&sString))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPushInteger(sString.GetLength()))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00657D80
int CVirtualMachineCommands::ExecuteCommandIsStringEmpty(int nCommandId, int nParameters)
{
    ECBase::ECString sString;
    if (!g_pVirtualMachine->StackPopString(&sString))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    BOOL bEmpty = sString.GetLength() == 0;
    if (!g_pVirtualMachine->StackPushInteger(bEmpty))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x006692A0
int CVirtualMachineCommands::ExecuteCommandCharToInt(int nCommandId, int nParameters)
{
    ECBase::ECString sString;
    if (!g_pVirtualMachine->StackPopString(&sString))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    int nChar = sString.CStr()[0];
    if (!g_pVirtualMachine->StackPushInteger(nChar))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064E8B0
int CVirtualMachineCommands::ExecuteCommandProbe(int nCommandId, int nParameters)
{
    ECBase::ECString sOutput;
    float fValue;
    if (!g_pVirtualMachine->StackPopString(&sOutput))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopFloat(&fValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00651AD0
int CVirtualMachineCommands::ExecuteCommandDEBUG_SendRawInputEvent(int nCommandId, int nParameters)
{
    int nFrameNumber = 0;
    ECBase::ECString sRawEventName;
    if (!g_pVirtualMachine->StackPopInteger(&nFrameNumber))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopString(&sRawEventName))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00652260
int CVirtualMachineCommands::ExecuteCommandIsPRC(int nCommandId, int nParameters)
{
    ECBase::ECString sDeprecated;
    int nDeprecated = 0;
    if (!g_pVirtualMachine->StackPopString(&sDeprecated))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nDeprecated))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPushInteger(FALSE))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064E290
int CVirtualMachineCommands::ExecuteCommandDEBUG_PrintToScreen(int nCommandId, int nParameters)
{
    ECBase::ECString sString;
    float fLife = 15.0f;
    int nPosFromTop = 12;
    if (!g_pVirtualMachine->StackPopString(&sString))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nPosFromTop))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopFloat(&fLife))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064E370
int CVirtualMachineCommands::ExecuteCommandPrintToLogWindow(int nCommandId, int nParameters)
{
    ECBase::ECString sString;
    if (!g_pVirtualMachine->StackPopString(&sString))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    ECBase::ECString sLogType;
    if (nParameters >= 2 && !g_pVirtualMachine->StackPopString(&sLogType))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00653650
int CVirtualMachineCommands::ExecuteCommandPrintResource(int nCommandId, int nParameters)
{
    ECBase::ECString sResource;
    int bPrepend;
    if (!g_pVirtualMachine->StackPopResource(&sResource))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&bPrepend))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065F0E0
int CVirtualMachineCommands::ExecuteCommandGetPlaceableKeyTag(int nCommandId, int nParameters)
{
    ECBase::ECString sKeyTag;
    unsigned long oidPlaceable;
    if (!g_pVirtualMachine->StackPopObject(&oidPlaceable))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCPlaceable* pPlaceable = g_pAppManager->GetPlaceableById(oidPlaceable);
    if (pPlaceable != NULL)
    {
        sKeyTag = pPlaceable->m_sKeyTag;
    }
    if (!g_pVirtualMachine->StackPushString(sKeyTag))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065F2E0
int CVirtualMachineCommands::ExecuteCommandGetPlaceablePopupText(int nCommandId, int nParameters)
{
    ECBase::ECString sPopupText;
    unsigned long oidPlaceable;
    if (!g_pVirtualMachine->StackPopObject(&oidPlaceable))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCPlaceable* pPlaceable = g_pAppManager->GetPlaceableById(oidPlaceable);
    if (pPlaceable != NULL)
    {
        sPopupText = pPlaceable->m_sPopupText.GetString();
    }
    if (!g_pVirtualMachine->StackPushString(sPopupText))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00664440
int CVirtualMachineCommands::ExecuteCommandSetLocName(int nCommandId, int nParameters)
{
    unsigned long oidObject = VM_OBJECT_INVALID;
    int nStringIndex;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nStringIndex))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCObject* pObject = g_pAppManager->GetObjectById(oidObject);
    if (pObject != NULL)
    {
        pObject->SetName(TlkString(nStringIndex));
    }
    return VM_SUCCESS;
}

// PC 0x00661250
int CVirtualMachineCommands::ExecuteCommandSetFollowerApprovalDescription(int nCommandId, int nParameters)
{
    unsigned long oidFollower;
    int nDescStrRef;
    if (!g_pVirtualMachine->StackPopObject(&oidFollower))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nDescStrRef))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCParty* pParty = g_pAppManager->GetParty();
    if (pParty != NULL)
    {
        pParty->SetApprovalDescription(oidFollower, TlkString(nDescStrRef));
    }
    return VM_SUCCESS;
}

// PC 0x00655E90
int CVirtualMachineCommands::ExecuteCommandResourceToString(int nCommandId, int nParameters)
{
    ECBase::ECString sResource;
    ECBase::ECString sResult;
    if (!g_pVirtualMachine->StackPopResource(&sResource))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    sResult = sResource;
    if (!g_pVirtualMachine->StackPushString(sResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00655FA0
int CVirtualMachineCommands::ExecuteCommandGetLocalInt(int nCommandId, int nParameters)
{
    ECBase::ECString sVarName;
    unsigned long oidObject;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopString(&sVarName))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CScriptVarTable* pVarTable = NULL;
    CGameObject* pObject = g_pAppManager->GetGameObjectById(oidObject);
    if (pObject != NULL)
    {
        if (pObject->m_nObjectType == C_OBJECT_TYPE_AREA)
        {
            pVarTable = &pObject->AsArea()->m_ScriptVars;
        }
        else if (pObject->m_nObjectType == C_OBJECT_TYPE_MODULE)
        {
            pVarTable = &pObject->AsModule()->m_ScriptVars;
        }
        else if (pObject->AsObject() != NULL)
        {
            pVarTable = &pObject->AsObject()->m_ScriptVars;
        }
    }
    int nValue = 0;
    if (pVarTable != NULL)
    {
        ECBase::ECIndexedString sName(g_pVirtualMachine->GetIndexedStringTable(), sVarName, 1);
        nValue = pVarTable->GetInteger(sName);
    }
    if (!g_pVirtualMachine->StackPushInteger(nValue))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00656120
int CVirtualMachineCommands::ExecuteCommandSetLocalInt(int nCommandId, int nParameters)
{
    ECBase::ECString sVarName;
    unsigned long oidObject;
    int nValue;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopString(&sVarName))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CScriptVarTable* pVarTable = NULL;
    CGameObject* pObject = g_pAppManager->GetGameObjectById(oidObject);
    if (pObject != NULL)
    {
        if (pObject->m_nObjectType == C_OBJECT_TYPE_AREA)
        {
            pVarTable = &pObject->AsArea()->m_ScriptVars;
        }
        else if (pObject->m_nObjectType == C_OBJECT_TYPE_MODULE)
        {
            pVarTable = &pObject->AsModule()->m_ScriptVars;
        }
        else if (pObject->AsObject() != NULL)
        {
            pVarTable = &pObject->AsObject()->m_ScriptVars;
        }
    }
    if (pVarTable != NULL)
    {
        ECBase::ECIndexedString sName(g_pVirtualMachine->GetIndexedStringTable(), sVarName, 1);
        pVarTable->SetInteger(sName, nValue, false, true);
    }
    return VM_SUCCESS;
}

// PC 0x00656290
int CVirtualMachineCommands::ExecuteCommandGetLocalFloat(int nCommandId, int nParameters)
{
    ECBase::ECString sVarName;
    unsigned long oidObject;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopString(&sVarName))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CScriptVarTable* pVarTable = NULL;
    CGameObject* pObject = g_pAppManager->GetGameObjectById(oidObject);
    if (pObject != NULL)
    {
        if (pObject->m_nObjectType == C_OBJECT_TYPE_AREA)
        {
            pVarTable = &pObject->AsArea()->m_ScriptVars;
        }
        else if (pObject->m_nObjectType == C_OBJECT_TYPE_MODULE)
        {
            pVarTable = &pObject->AsModule()->m_ScriptVars;
        }
        else if (pObject->AsObject() != NULL)
        {
            pVarTable = &pObject->AsObject()->m_ScriptVars;
        }
    }
    float fValue = 0.0f;
    if (pVarTable != NULL)
    {
        ECBase::ECIndexedString sName(g_pVirtualMachine->GetIndexedStringTable(), sVarName, 1);
        fValue = pVarTable->GetFloat(sName);
    }
    if (!g_pVirtualMachine->StackPushFloat(fValue))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00656420
int CVirtualMachineCommands::ExecuteCommandSetLocalFloat(int nCommandId, int nParameters)
{
    ECBase::ECString sVarName;
    unsigned long oidObject;
    float fValue;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopString(&sVarName))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopFloat(&fValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CScriptVarTable* pVarTable = NULL;
    CGameObject* pObject = g_pAppManager->GetGameObjectById(oidObject);
    if (pObject != NULL)
    {
        if (pObject->m_nObjectType == C_OBJECT_TYPE_AREA)
        {
            pVarTable = &pObject->AsArea()->m_ScriptVars;
        }
        else if (pObject->m_nObjectType == C_OBJECT_TYPE_MODULE)
        {
            pVarTable = &pObject->AsModule()->m_ScriptVars;
        }
        else if (pObject->AsObject() != NULL)
        {
            pVarTable = &pObject->AsObject()->m_ScriptVars;
        }
    }
    if (pVarTable != NULL)
    {
        ECBase::ECIndexedString sName(g_pVirtualMachine->GetIndexedStringTable(), sVarName, 1);
        pVarTable->SetFloat(sName, fValue, false, true);
    }
    return VM_SUCCESS;
}

// PC 0x00656590
int CVirtualMachineCommands::ExecuteCommandGetLocalString(int nCommandId, int nParameters)
{
    ECBase::ECString sVarName;
    ECBase::ECString sValue;
    unsigned long oidObject;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopString(&sVarName))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CScriptVarTable* pVarTable = NULL;
    CGameObject* pObject = g_pAppManager->GetGameObjectById(oidObject);
    if (pObject != NULL)
    {
        if (pObject->m_nObjectType == C_OBJECT_TYPE_AREA)
        {
            pVarTable = &pObject->AsArea()->m_ScriptVars;
        }
        else if (pObject->m_nObjectType == C_OBJECT_TYPE_MODULE)
        {
            pVarTable = &pObject->AsModule()->m_ScriptVars;
        }
        else if (pObject->AsObject() != NULL)
        {
            pVarTable = &pObject->AsObject()->m_ScriptVars;
        }
    }
    if (pVarTable != NULL)
    {
        ECBase::ECIndexedString sName(g_pVirtualMachine->GetIndexedStringTable(), sVarName, 1);
        sValue = pVarTable->GetString(sName);
    }
    if (!g_pVirtualMachine->StackPushString(sValue))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00656750
int CVirtualMachineCommands::ExecuteCommandSetLocalString(int nCommandId, int nParameters)
{
    ECBase::ECString sVarName;
    ECBase::ECString sValue;
    unsigned long oidObject;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopString(&sVarName))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopString(&sValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CScriptVarTable* pVarTable = NULL;
    CGameObject* pObject = g_pAppManager->GetGameObjectById(oidObject);
    if (pObject != NULL)
    {
        if (pObject->m_nObjectType == C_OBJECT_TYPE_AREA)
        {
            pVarTable = &pObject->AsArea()->m_ScriptVars;
        }
        else if (pObject->m_nObjectType == C_OBJECT_TYPE_MODULE)
        {
            pVarTable = &pObject->AsModule()->m_ScriptVars;
        }
        else if (pObject->AsObject() != NULL)
        {
            pVarTable = &pObject->AsObject()->m_ScriptVars;
        }
    }
    if (pVarTable != NULL)
    {
        ECBase::ECIndexedString sName(g_pVirtualMachine->GetIndexedStringTable(), sVarName, 1);
        pVarTable->SetString(sName, sValue, false, true);
    }
    return VM_SUCCESS;
}

// PC 0x006568D0
int CVirtualMachineCommands::ExecuteCommandGetLocalObject(int nCommandId, int nParameters)
{
    ECBase::ECString sVarName;
    unsigned long oidObject;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopString(&sVarName))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CScriptVarTable* pVarTable = NULL;
    CGameObject* pObject = g_pAppManager->GetGameObjectById(oidObject);
    if (pObject != NULL)
    {
        if (pObject->m_nObjectType == C_OBJECT_TYPE_AREA)
        {
            pVarTable = &pObject->AsArea()->m_ScriptVars;
        }
        else if (pObject->m_nObjectType == C_OBJECT_TYPE_MODULE)
        {
            pVarTable = &pObject->AsModule()->m_ScriptVars;
        }
        else if (pObject->AsObject() != NULL)
        {
            pVarTable = &pObject->AsObject()->m_ScriptVars;
        }
    }
    unsigned long oidValue = VM_OBJECT_INVALID;
    if (pVarTable != NULL)
    {
        ECBase::ECIndexedString sName(g_pVirtualMachine->GetIndexedStringTable(), sVarName, 1);
        oidValue = pVarTable->GetObject(sName);
    }
    if (!g_pVirtualMachine->StackPushObject(oidValue))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00656A50
int CVirtualMachineCommands::ExecuteCommandSetLocalObject(int nCommandId, int nParameters)
{
    ECBase::ECString sVarName;
    unsigned long oidObject;
    unsigned long oidValue;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopString(&sVarName))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopObject(&oidValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CScriptVarTable* pVarTable = NULL;
    CGameObject* pObject = g_pAppManager->GetGameObjectById(oidObject);
    if (pObject != NULL)
    {
        if (pObject->m_nObjectType == C_OBJECT_TYPE_AREA)
        {
            pVarTable = &pObject->AsArea()->m_ScriptVars;
        }
        else if (pObject->m_nObjectType == C_OBJECT_TYPE_MODULE)
        {
            pVarTable = &pObject->AsModule()->m_ScriptVars;
        }
        else if (pObject->AsObject() != NULL)
        {
            pVarTable = &pObject->AsObject()->m_ScriptVars;
        }
    }
    if (pVarTable != NULL)
    {
        ECBase::ECIndexedString sName(g_pVirtualMachine->GetIndexedStringTable(), sVarName, 1);
        pVarTable->SetObject(sName, oidValue, false, true);
    }
    return VM_SUCCESS;
}

// PC 0x00656BC0
int CVirtualMachineCommands::ExecuteCommandGetLocalLocation(int nCommandId, int nParameters)
{
    ECBase::ECString sVarName;
    CScriptLocation* pLocation = NULL;
    unsigned long oidObject;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopString(&sVarName))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CScriptVarTable* pVarTable = NULL;
    CGameObject* pObject = g_pAppManager->GetGameObjectById(oidObject);
    if (pObject != NULL)
    {
        if (pObject->m_nObjectType == C_OBJECT_TYPE_AREA)
        {
            pVarTable = &pObject->AsArea()->m_ScriptVars;
        }
        else if (pObject->m_nObjectType == C_OBJECT_TYPE_MODULE)
        {
            pVarTable = &pObject->AsModule()->m_ScriptVars;
        }
        else if (pObject->AsObject() != NULL)
        {
            pVarTable = &pObject->AsObject()->m_ScriptVars;
        }
    }
    if (pVarTable != NULL)
    {
        ECBase::ECIndexedString sName(g_pVirtualMachine->GetIndexedStringTable(), sVarName, 1);
        pLocation = pVarTable->GetLocation(sName);
    }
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

// PC 0x00656D60
int CVirtualMachineCommands::ExecuteCommandSetLocalLocation(int nCommandId, int nParameters)
{
    ECBase::ECString sVarName;
    unsigned long oidObject;
    CScriptLocation* pLocation;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopString(&sVarName))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopEngineStructure(ENGINE_STRUCTURE_LOCATION, (void**)&pLocation))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CScriptVarTable* pVarTable = NULL;
    CGameObject* pObject = g_pAppManager->GetGameObjectById(oidObject);
    if (pObject != NULL)
    {
        if (pObject->m_nObjectType == C_OBJECT_TYPE_AREA)
        {
            pVarTable = &pObject->AsArea()->m_ScriptVars;
        }
        else if (pObject->m_nObjectType == C_OBJECT_TYPE_MODULE)
        {
            pVarTable = &pObject->AsModule()->m_ScriptVars;
        }
        else if (pObject->AsObject() != NULL)
        {
            pVarTable = &pObject->AsObject()->m_ScriptVars;
        }
    }
    if (pVarTable != NULL)
    {
        ECBase::ECIndexedString sName(g_pVirtualMachine->GetIndexedStringTable(), sVarName, 1);
        pVarTable->SetLocation(sName, pLocation, false, true);
    }
    if (pLocation != NULL)
    {
        delete pLocation;
    }
    return VM_SUCCESS;
}

// PC 0x00657070
int CVirtualMachineCommands::ExecuteCommandSetLocalPlayer(int nCommandId, int nParameters)
{
    ECBase::ECString sVarName;
    unsigned long oidObject;
    unsigned long* pPlayer;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopString(&sVarName))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopEngineStructure(ENGINE_STRUCTURE_PLAYER, (void**)&pPlayer))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CScriptVarTable* pVarTable = NULL;
    CGameObject* pObject = g_pAppManager->GetGameObjectById(oidObject);
    if (pObject != NULL)
    {
        if (pObject->m_nObjectType == C_OBJECT_TYPE_AREA)
        {
            pVarTable = &pObject->AsArea()->m_ScriptVars;
        }
        else if (pObject->m_nObjectType == C_OBJECT_TYPE_MODULE)
        {
            pVarTable = &pObject->AsModule()->m_ScriptVars;
        }
        else if (pObject->AsObject() != NULL)
        {
            pVarTable = &pObject->AsObject()->m_ScriptVars;
        }
    }
    if (pVarTable != NULL)
    {
        ECBase::ECIndexedString sName(g_pVirtualMachine->GetIndexedStringTable(), sVarName, 1);
        pVarTable->SetPlayer(sName, *pPlayer, false, true);
    }
    delete pPlayer;
    return VM_SUCCESS;
}

// PC 0x006571F0
int CVirtualMachineCommands::ExecuteCommandGetLocalEvent(int nCommandId, int nParameters)
{
    ECBase::ECString sVarName;
    CScriptEvent* pEvent = NULL;
    unsigned long oidObject;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopString(&sVarName))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CScriptVarTable* pVarTable = NULL;
    CGameObject* pObject = g_pAppManager->GetGameObjectById(oidObject);
    if (pObject != NULL)
    {
        if (pObject->m_nObjectType == C_OBJECT_TYPE_AREA)
        {
            pVarTable = &pObject->AsArea()->m_ScriptVars;
        }
        else if (pObject->m_nObjectType == C_OBJECT_TYPE_MODULE)
        {
            pVarTable = &pObject->AsModule()->m_ScriptVars;
        }
        else if (pObject->AsObject() != NULL)
        {
            pVarTable = &pObject->AsObject()->m_ScriptVars;
        }
    }
    if (pVarTable != NULL)
    {
        ECBase::ECIndexedString sName(g_pVirtualMachine->GetIndexedStringTable(), sVarName, 1);
        pEvent = pVarTable->GetEvent(sName);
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

// PC 0x00657380
int CVirtualMachineCommands::ExecuteCommandSetLocalEvent(int nCommandId, int nParameters)
{
    ECBase::ECString sVarName;
    unsigned long oidObject;
    CScriptEvent* pEvent;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopString(&sVarName))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopEngineStructure(ENGINE_STRUCTURE_EVENT, (void**)&pEvent))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CScriptVarTable* pVarTable = NULL;
    CGameObject* pObject = g_pAppManager->GetGameObjectById(oidObject);
    if (pObject != NULL)
    {
        if (pObject->m_nObjectType == C_OBJECT_TYPE_AREA)
        {
            pVarTable = &pObject->AsArea()->m_ScriptVars;
        }
        else if (pObject->m_nObjectType == C_OBJECT_TYPE_MODULE)
        {
            pVarTable = &pObject->AsModule()->m_ScriptVars;
        }
        else if (pObject->AsObject() != NULL)
        {
            pVarTable = &pObject->AsObject()->m_ScriptVars;
        }
    }
    if (pVarTable != NULL)
    {
        ECBase::ECIndexedString sName(g_pVirtualMachine->GetIndexedStringTable(), sVarName, 1);
        pVarTable->SetEvent(sName, pEvent, false, true);
    }
    if (pEvent != NULL)
    {
        delete pEvent;
    }
    return VM_SUCCESS;
}

// PC 0x00657500
int CVirtualMachineCommands::ExecuteCommandGetLocalCommand(int nCommandId, int nParameters)
{
    ECBase::ECString sVarName;
    CSAICommand* pCommand = NULL;
    unsigned long oidObject;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopString(&sVarName))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CScriptVarTable* pVarTable = NULL;
    CGameObject* pObject = g_pAppManager->GetGameObjectById(oidObject);
    if (pObject != NULL)
    {
        if (pObject->m_nObjectType == C_OBJECT_TYPE_AREA)
        {
            pVarTable = &pObject->AsArea()->m_ScriptVars;
        }
        else if (pObject->m_nObjectType == C_OBJECT_TYPE_MODULE)
        {
            pVarTable = &pObject->AsModule()->m_ScriptVars;
        }
        else if (pObject->AsObject() != NULL)
        {
            pVarTable = &pObject->AsObject()->m_ScriptVars;
        }
    }
    if (pVarTable != NULL)
    {
        ECBase::ECIndexedString sName(g_pVirtualMachine->GetIndexedStringTable(), sVarName, 1);
        pCommand = pVarTable->GetCommand(sName);
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(ENGINE_STRUCTURE_COMMAND, pCommand))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00657980
int CVirtualMachineCommands::ExecuteCommandGetLocalResource(int nCommandId, int nParameters)
{
    ECBase::ECString sVarName;
    ECBase::ECString sValue;
    unsigned long oidObject;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopString(&sVarName))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CScriptVarTable* pVarTable = NULL;
    CGameObject* pObject = g_pAppManager->GetGameObjectById(oidObject);
    if (pObject != NULL)
    {
        if (pObject->m_nObjectType == C_OBJECT_TYPE_AREA)
        {
            pVarTable = &pObject->AsArea()->m_ScriptVars;
        }
        else if (pObject->m_nObjectType == C_OBJECT_TYPE_MODULE)
        {
            pVarTable = &pObject->AsModule()->m_ScriptVars;
        }
        else if (pObject->AsObject() != NULL)
        {
            pVarTable = &pObject->AsObject()->m_ScriptVars;
        }
    }
    if (pVarTable != NULL)
    {
        ECBase::ECIndexedString sName(g_pVirtualMachine->GetIndexedStringTable(), sVarName, 1);
        sValue = pVarTable->GetResource(sName);
    }
    if (!g_pVirtualMachine->StackPushResource(sValue))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00657B40
int CVirtualMachineCommands::ExecuteCommandSetLocalResource(int nCommandId, int nParameters)
{
    ECBase::ECString sVarName;
    ECBase::ECString sValue;
    unsigned long oidObject;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopString(&sVarName))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopResource(&sValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CScriptVarTable* pVarTable = NULL;
    CGameObject* pObject = g_pAppManager->GetGameObjectById(oidObject);
    if (pObject != NULL)
    {
        if (pObject->m_nObjectType == C_OBJECT_TYPE_AREA)
        {
            pVarTable = &pObject->AsArea()->m_ScriptVars;
        }
        else if (pObject->m_nObjectType == C_OBJECT_TYPE_MODULE)
        {
            pVarTable = &pObject->AsModule()->m_ScriptVars;
        }
        else if (pObject->AsObject() != NULL)
        {
            pVarTable = &pObject->AsObject()->m_ScriptVars;
        }
    }
    if (pVarTable != NULL)
    {
        ECBase::ECIndexedString sName(g_pVirtualMachine->GetIndexedStringTable(), sVarName, 1);
        pVarTable->SetResource(sName, sValue, false, true);
    }
    return VM_SUCCESS;
}

// PC 0x00656EF0
int CVirtualMachineCommands::ExecuteCommandGetLocalPlayer(int nCommandId, int nParameters)
{
    ECBase::ECString sVarName;
    unsigned long oidObject;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopString(&sVarName))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CScriptVarTable* pVarTable = NULL;
    CGameObject* pObject = g_pAppManager->GetGameObjectById(oidObject);
    if (pObject != NULL)
    {
        if (pObject->m_nObjectType == C_OBJECT_TYPE_AREA)
        {
            pVarTable = &pObject->AsArea()->m_ScriptVars;
        }
        else if (pObject->m_nObjectType == C_OBJECT_TYPE_MODULE)
        {
            pVarTable = &pObject->AsModule()->m_ScriptVars;
        }
        else if (pObject->AsObject() != NULL)
        {
            pVarTable = &pObject->AsObject()->m_ScriptVars;
        }
    }
    unsigned long oidPlayer = VM_OBJECT_INVALID;
    if (pVarTable != NULL)
    {
        ECBase::ECIndexedString sName(g_pVirtualMachine->GetIndexedStringTable(), sVarName, 1);
        oidPlayer = pVarTable->GetPlayer(sName);
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(ENGINE_STRUCTURE_PLAYER, (void*)oidPlayer))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0066CC30
int CVirtualMachineCommands::ExecuteCommandGetCreatureMana(int nCommandId, int nParameters)
{
    unsigned long oidCreature;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    int nMana = -1;
    CCCreature* pCreature = g_pAppManager->GetCreatureById(oidCreature);
    if (pCreature != NULL)
    {
        if (pCreature->m_attrStats.GetValue() != NULL)
        {
            nMana = (int)pCreature->m_attrStats.GetValue()->m_Properties.GetCurrentValue(PROPERTY_DEPLETABLE_MANA_STAMINA);
        }
    }
    if (!g_pVirtualMachine->StackPushInteger(nMana))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0066CD00
int CVirtualMachineCommands::ExecuteCommandSetCreatureMana(int nCommandId, int nParameters)
{
    unsigned long oidCreature;
    int nMana;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nMana))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCCreature* pCreature = g_pAppManager->GetCreatureById(oidCreature);
    if (pCreature != NULL)
    {
        if (pCreature->m_attrStats.GetValue() != NULL)
        {
            float fMana = (float)nMana;
            pCreature->m_attrStats.GetValue()->m_Properties.SetCurrentValue(PROPERTY_DEPLETABLE_MANA_STAMINA, fMana);
        }
    }
    return VM_SUCCESS;
}

// PC 0x0066CDC0
int CVirtualMachineCommands::ExecuteCommandGetCreatureMaxMana(int nCommandId, int nParameters)
{
    unsigned long oidCreature;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    int nMaxMana = -1;
    CCCreature* pCreature = g_pAppManager->GetCreatureById(oidCreature);
    if (pCreature != NULL)
    {
        if (pCreature->m_attrStats.GetValue() != NULL)
        {
            nMaxMana = (int)pCreature->m_attrStats.GetValue()->m_Properties.GetTotalValue(PROPERTY_DEPLETABLE_MANA_STAMINA);
        }
    }
    if (!g_pVirtualMachine->StackPushInteger(nMaxMana))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0066CE90
int CVirtualMachineCommands::ExecuteCommandSetCreatureMaxMana(int nCommandId, int nParameters)
{
    unsigned long oidCreature;
    int nMaxMana;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nMaxMana))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCCreature* pCreature = g_pAppManager->GetCreatureById(oidCreature);
    if (pCreature != NULL)
    {
        if (pCreature->m_attrStats.GetValue() != NULL)
        {
            float fMaxMana = (float)nMaxMana;
            pCreature->m_attrStats.GetValue()->m_Properties.SetBaseValue(PROPERTY_DEPLETABLE_MANA_STAMINA, fMaxMana);
        }
    }
    return VM_SUCCESS;
}

// PC 0x00654700
int CVirtualMachineCommands::ExecuteCommandGetHashedM2DAInt(int nCommandId, int nParameters)
{
    int n2DA = -1;
    int nColumnHash = 0;
    int nRow = 0;
    int nValue = 0;
    if (!g_pVirtualMachine->StackPopInteger(&n2DA))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nColumnHash))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nRow))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (n2DA != -1)
    {
        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
        C2DASource* p2DA = p2DArrays->Get2DA(n2DA);
        if (p2DA != NULL)
        {
            p2DA->GetInteger(nRow, nColumnHash, nValue);
        }
    }
    if (!g_pVirtualMachine->StackPushInteger(nValue))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}
