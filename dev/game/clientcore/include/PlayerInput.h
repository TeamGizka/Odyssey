#ifndef PLAYERINPUT_H
#define PLAYERINPUT_H

class PlayerInput
{
public:
    void SetQuadrupedControls(bool a_bQuadruped);
};

extern PlayerInput* g_pPlayerInput;

#endif // PLAYERINPUT_H
