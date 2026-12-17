#ifndef SVMACHINECOMMANDS_H
#define SVMACHINECOMMANDS_H

#include "../Shared/Math/Vector.h"
#include "../Shared/Script/scriptvm.h"
#include "../Shared/TlkString.h"

#define PI 3.14159f

#define VM_SUCCESS 0

class CClientVirtualMachineCommands : public CVirtualMachineCmdImplementer
{
public:
    int ExecuteCommandPrintInteger(int nCommandId, int nParameters);
    int ExecuteCommandPrintString(int nCommandId, int nParameters);
    int ExecuteCommandPrintObject(int nCommandId, int nParameters);
    int ExecuteCommandPrintVector(int nCommandId, int nParameters);
    int ExecuteCommandPrintToLogAndFlush(int nCommandId, int nParameters);
    int ExecuteCommandGetLowResTimer(int nCommandId, int nParameters);
    int ExecuteCommandRandom(int nCommandId, int nParameters);
    int ExecuteCommandAbs(int nCommandId, int nParameters);
    int ExecuteCommandFabs(int nCommandId, int nParameters);
    int ExecuteCommandCos(int nCommandId, int nParameters);
    int ExecuteCommandSin(int nCommandId, int nParameters);
    int ExecuteCommandTan(int nCommandId, int nParameters);
    int ExecuteCommandAcos(int nCommandId, int nParameters);
    int ExecuteCommandAsin(int nCommandId, int nParameters);
    int ExecuteCommandAtan(int nCommandId, int nParameters);
    int ExecuteCommandLog(int nCommandId, int nParameters);
    int ExecuteCommandPow(int nCommandId, int nParameters);
    int ExecuteCommandSqrt(int nCommandId, int nParameters);
    int ExecuteCommandIsVectorEmpty(int nCommandId, int nParameters);
    int ExecuteCommandVector(int nCommandId, int nParameters);
    int ExecuteCommandGetVectorMagnitude(int nCommandId, int nParameters);
    int ExecuteCommandGetVectorNormalize(int nCommandId, int nParameters);
    int ExecuteCommandAngleToVector(int nCommandId, int nParameters);
    int ExecuteCommandVectorToAngle(int nCommandId, int nParameters);
    int ExecuteCommandIntToFloat(int nCommandId, int nParameters);
    int ExecuteCommandFloatToInt(int nCommandId, int nParameters);
    int ExecuteCommandFeetToMeters(int nCommandId, int nParameters);
    int ExecuteCommandYardsToMeters(int nCommandId, int nParameters);
    int ExecuteCommandIntToString(int nCommandId, int nParameters);
    int ExecuteCommandHexStringToInt(int nCommandId, int nParameters);
    int ExecuteCommandStringToFloat(int nCommandId, int nParameters);
    int ExecuteCommandObjectToString(int nCommandId, int nParameters);
    int ExecuteCommandVectorToString(int nCommandId, int nParameters);
    int ExecuteCommandStringToVector(int nCommandId, int nParameters);
    int ExecuteCommandIntToHexString(int nCommandId, int nParameters);
    int ExecuteCommandIntToChar(int nCommandId, int nParameters);
    int ExecuteCommandStringUpperCase(int nCommandId, int nParameters);
    int ExecuteCommandStringLowerCase(int nCommandId, int nParameters);
    int ExecuteCommandStringRight(int nCommandId, int nParameters);
    int ExecuteCommandStringLeft(int nCommandId, int nParameters);
    int ExecuteCommandInsertString(int nCommandId, int nParameters);
    int ExecuteCommandSubString(int nCommandId, int nParameters);
    int ExecuteCommandFindSubString(int nCommandId, int nParameters);
    int ExecuteCommandGetStringByStringId(int nCommandId, int nParameters);
};

#endif // SVMACHINECOMMANDS_H
