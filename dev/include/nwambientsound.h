#ifndef __NWAMBIENTSOUND_H__
#define __NWAMBIENTSOUND_H__

class CSWAmbientSound
{
public:
    CSWAmbientSound()
    {
        m_bMusicEnabled = TRUE;
        m_nMusicDelay = 5000;
        m_nMusicDayTrack = 2;
        m_nMusicNightTrack = 3;
        m_bBattleMusic = FALSE;
        m_nBattleMusicTrack = 1;
        m_bAmbientPlaying = TRUE;
        m_nAmbientDayTrack = 1;
        m_nAmbientNightTrack = 2;
        m_nAmbientDayVolume = 0;
        m_nAmbientNightVolume = 0;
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

    BOOL m_bMusicEnabled;
    int m_nMusicDelay;
    int m_nMusicDayTrack;
    int m_nMusicNightTrack;
    BOOL m_bBattleMusic;
    int m_nBattleMusicTrack;
    BOOL m_bAmbientPlaying;
    int m_nAmbientDayTrack;
    int m_nAmbientNightTrack;
    unsigned char m_nAmbientDayVolume;
    unsigned char m_nAmbientNightVolume;

};

#endif
