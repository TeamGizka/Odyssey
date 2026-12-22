#ifndef __NWAMBIENTSOUND_H__
#define __NWAMBIENTSOUND_H__

class CSWAmbientSound
{
public:
    CSWAmbientSound()
    {
        m_bMusicPlaying = TRUE;
        m_nMusicDelay = 5000;
        m_nMusicDayTrack = 2;
        m_nMusicNightTrack = 3;
        m_bBattlePlaying = FALSE;
        m_nBattleTrack = 1;
        m_bSoundPlaying = TRUE;
        m_nSoundDayTrack = 1;
        m_nSoundNightTrack = 2;
        m_nDayVolume = 0;
        m_nNightVolume = 0;
    }

    ~CSWAmbientSound() {}

    virtual void PlayMusic(BOOL bPlay) = 0;
    virtual void SetMusicDelay(int nDelay) = 0;
    virtual void SetMusicDayTrack(int nTrack, BOOL bStreamingMusicForMovie) = 0;
    virtual void SetMusicNightTrack(int nTrack, BOOL bStreamingMusicForMovie) = 0;
    virtual void PlayBattleMusic(BOOL bPlay) = 0;
    virtual void SetBattleMusicTrack(int nTrack) = 0;
    virtual void PlayAmbientSound(BOOL bPlay) = 0;
    virtual void SetAmbientDayTrack(int nTrack) = 0;
    virtual void SetAmbientNightTrack(int nTrack) = 0;

    BOOL m_bMusicPlaying;
    int m_nMusicDelay;
    int m_nMusicDayTrack;
    int m_nMusicNightTrack;
    BOOL m_bBattlePlaying;
    int m_nBattleTrack;
    BOOL m_bSoundPlaying;
    int m_nSoundDayTrack;
    int m_nSoundNightTrack;
    unsigned char m_nDayVolume;
    unsigned char m_nNightVolume;

};

#endif
