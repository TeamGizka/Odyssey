#ifndef ANIMATIONEVENT_H
#define ANIMATIONEVENT_H

enum
{
    ANIMATION_EVENT_IMPACT = 9,
    ANIMATION_EVENT_PROJECTILE_FIRE = 10,
    ANIMATION_EVENT_BLEND_START = 11,
    ANIMATION_EVENT_ANIM_DONE = 13,
    ANIMATION_EVENT_EMITTER_DETONATE = 16,
    ANIMATION_EVENT_GAME_SPEED = 33,
    ANIMATION_EVENT_ATTACH_POINT = 34,
    ANIMATION_EVENT_ATTACH_POINT_ROTATION = 37,
    ANIMATION_EVENT_VFX_INSTANT = 38
};

class AnimationEvent
{
public:
    int GetAnimationId() const;

    int           m_nType;
    unsigned char m_aEventData[20];
    int           m_nAnimation;
    union
    {
        int            m_nParameter;
        const wchar_t* m_szParameter;
    };
};

#endif // ANIMATIONEVENT_H
