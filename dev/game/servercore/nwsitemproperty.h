#ifndef __NWSITEMPROPERTY_H__
#define __NWSITEMPROPERTY_H__

class CSWSCreature;
class CSWSItem;
class CSWItemProperty;



class CItemPropertyApplierRemover
{
public:
    CItemPropertyApplierRemover()
    {
    }

    virtual ~CItemPropertyApplierRemover()
    {
    }

    virtual void InitializeItemProperties() = 0;
    virtual int OnItemPropertyApplied(CSWSItem* pItem,
                                      CSWItemProperty* pProperty,
                                      CSWSCreature* pCreature,
                                      unsigned long nIndex, BOOL bLoading) = 0;
    virtual int OnItemPropertyRemoved(CSWSItem* pItem,
                                      CSWItemProperty* pProperty,
                                      CSWSCreature* pCreature,
                                      unsigned long nIndex) = 0;
};

class CSWSItemPropertyHandler : public CItemPropertyApplierRemover
{
public:
    typedef int (CSWSItemPropertyHandler::*ITEM_PROPERTY_APPLY)(
        CSWSItem* pItem, CSWItemProperty* pProperty, CSWSCreature* pCreature,
        unsigned long nIndex, BOOL bLoading);
    typedef int (CSWSItemPropertyHandler::*ITEM_PROPERTY_REMOVE)(
        CSWSItem* pItem, CSWItemProperty* pProperty, CSWSCreature* pCreature,
        unsigned long nIndex);

    virtual ~CSWSItemPropertyHandler();

    virtual void InitializeItemProperties();
    virtual int OnItemPropertyApplied(CSWSItem* pItem,
                                      CSWItemProperty* pProperty,
                                      CSWSCreature* pCreature,
                                      unsigned long nIndex, BOOL bLoading);
    virtual int OnItemPropertyRemoved(CSWSItem* pItem,
                                      CSWItemProperty* pProperty,
                                      CSWSCreature* pCreature,
                                      unsigned long nIndex);

    int ApplyEnhancementBonus(CSWSItem* pItem, CSWItemProperty* pProperty,
                              CSWSCreature* pCreature, unsigned long nIndex,
                              BOOL bLoading);
    int ApplyEnhancementPenalty(CSWSItem* pItem, CSWItemProperty* pProperty,
                                CSWSCreature* pCreature, unsigned long nIndex,
                                BOOL bLoading);
    int ApplyDamageBonus(CSWSItem* pItem, CSWItemProperty* pProperty,
                         CSWSCreature* pCreature, unsigned long nIndex,
                         BOOL bLoading);
    int ApplyAttackBonus(CSWSItem* pItem, CSWItemProperty* pProperty,
                         CSWSCreature* pCreature, unsigned long nIndex,
                         BOOL bLoading);
    int ApplyAttackPenalty(CSWSItem* pItem, CSWItemProperty* pProperty,
                           CSWSCreature* pCreature, unsigned long nIndex,
                           BOOL bLoading);
    int ApplyLight(CSWSItem* pItem, CSWItemProperty* pProperty,
                   CSWSCreature* pCreature, unsigned long nIndex, BOOL bLoading);
    int ApplyAbilityBonus(CSWSItem* pItem, CSWItemProperty* pProperty,
                          CSWSCreature* pCreature, unsigned long nIndex,
                          BOOL bLoading);
    int ApplyACBonus(CSWSItem* pItem, CSWItemProperty* pProperty,
                     CSWSCreature* pCreature, unsigned long nIndex,
                     BOOL bLoading);
    int ApplyImprovedForceResistance(CSWSItem* pItem,
                                     CSWItemProperty* pProperty,
                                     CSWSCreature* pCreature,
                                     unsigned long nIndex, BOOL bLoading);
    int ApplyChangedSavingThrow(CSWSItem* pItem, int nSaveValue,
                                CSWItemProperty* pProperty,
                                CSWSCreature* pCreature, BOOL bLoading);
    int ApplyChangedSavingThrowVsX(CSWSItem* pItem, int nSaveValue, CSWItemProperty* pProperty, CSWSCreature* pCreature, BOOL bLoading);
    int ApplySpecialWalk(CSWSItem* pItem, CSWItemProperty* pProperty,
                         CSWSCreature* pCreature, unsigned long nIndex,
                         BOOL bLoading);
    int ApplyTrueSeeing(CSWSItem* pItem, CSWItemProperty* pProperty,
                        CSWSCreature* pCreature, unsigned long nIndex,
                        BOOL bLoading);
    int ApplyFreedomOfMovement(CSWSItem* pItem, CSWItemProperty* pProperty,
                               CSWSCreature* pCreature, unsigned long nIndex,
                               BOOL bLoading);
    int ApplyBonusFeat(CSWSItem* pItem, CSWItemProperty* pProperty,
                       CSWSCreature* pCreature, unsigned long nIndex,
                       BOOL bLoading);
    int ApplyDamageImmunity(CSWSItem* pItem, CSWItemProperty* pProperty,
                            CSWSCreature* pCreature, unsigned long nIndex,
                            BOOL bLoading);
    int ApplyDamagePenalty(CSWSItem* pItem, CSWItemProperty* pProperty,
                           CSWSCreature* pCreature, unsigned long nIndex,
                           BOOL bLoading);
    int ApplyDamageReduction(CSWSItem* pItem, CSWItemProperty* pProperty,
                             CSWSCreature* pCreature, unsigned long nIndex,
                             BOOL bLoading);
    int ApplyDamageResistance(CSWSItem* pItem, CSWItemProperty* pProperty,
                              CSWSCreature* pCreature, unsigned long nIndex,
                              BOOL bLoading);
    int ApplyDamageVulnerability(CSWSItem* pItem, CSWItemProperty* pProperty,
                                 CSWSCreature* pCreature, unsigned long nIndex,
                                 BOOL bLoading);
    int ApplyDecreaseAbilityScore(CSWSItem* pItem, CSWItemProperty* pProperty,
                                  CSWSCreature* pCreature, unsigned long nIndex,
                                  BOOL bLoading);
    int ApplyDecreaseAC(CSWSItem* pItem, CSWItemProperty* pProperty,
                        CSWSCreature* pCreature, unsigned long nIndex,
                        BOOL bLoading);
    int ApplyDecreaseSkillModifier(CSWSItem* pItem, CSWItemProperty* pProperty,
                                   CSWSCreature* pCreature,
                                   unsigned long nIndex, BOOL bLoading);
    int ApplyImmunity(CSWSItem* pItem, CSWItemProperty* pProperty,
                      CSWSCreature* pCreature, unsigned long nIndex,
                      BOOL bLoading);
    int ApplySkillBonus(CSWSItem* pItem, CSWItemProperty* pProperty,
                        CSWSCreature* pCreature, unsigned long nIndex,
                        BOOL bLoading);
    int ApplyRegeneration(CSWSItem* pItem, CSWItemProperty* pProperty,
                          CSWSCreature* pCreature, unsigned long nIndex,
                          BOOL bLoading);
    int ApplyBlasterBoltDeflectionIncrease(CSWSItem* pItem,
                                           CSWItemProperty* pProperty,
                                           CSWSCreature* pCreature,
                                           unsigned long nIndex, BOOL bLoading);
    int ApplyBlasterBoltDeflectionDecrease(CSWSItem* pItem,
                                           CSWItemProperty* pProperty,
                                           CSWSCreature* pCreature,
                                           unsigned long nIndex, BOOL bLoading);
    int ApplyDisguise(CSWSItem* pItem, CSWItemProperty* pProperty,
                      CSWSCreature* pCreature, unsigned long nIndex,
                      BOOL bLoading);
    int ApplyDampenSound(CSWSItem* pItem, CSWItemProperty* pProperty, CSWSCreature* pCreature, unsigned long nIndex, BOOL bLoading);
    int RemoveDampenSound(CSWSItem* pItem, CSWItemProperty* pProperty, CSWSCreature* pCreature, unsigned long nIndex);
    int ApplyDoorCutting(CSWSItem* pItem, CSWItemProperty* pProperty, CSWSCreature* pCreature, unsigned long nIndex, BOOL bLoading);
    int ApplyDoorSabering(CSWSItem* pItem, CSWItemProperty* pProperty, CSWSCreature* pCreature, unsigned long nIndex, BOOL bLoading);
    int ApplySniperBonus(CSWSItem* pItem, CSWItemProperty* pProperty, CSWSCreature* pCreature, unsigned long nIndex, BOOL bLoading);
    int ApplyRapidShotBonus(CSWSItem* pItem, CSWItemProperty* pProperty, CSWSCreature* pCreature, unsigned long nIndex, BOOL bLoading);
    int ApplyMaxDexBonus(CSWSItem* pItem, CSWItemProperty* pProperty, CSWSCreature* pCreature, unsigned long nIndex, BOOL bLoading);
    int RemoveMaxDexBonus(CSWSItem* pItem, CSWItemProperty* pProperty, CSWSCreature* pCreature, unsigned long nIndex);
    int RemoveEnhancementBonus(CSWSItem* pItem, CSWItemProperty* pProperty,
                               CSWSCreature* pCreature, unsigned long nIndex);
    int RemoveEnhancementPenalty(CSWSItem* pItem, CSWItemProperty* pProperty,
                                 CSWSCreature* pCreature, unsigned long nIndex);
    int RemoveDamageBonus(CSWSItem* pItem, CSWItemProperty* pProperty,
                          CSWSCreature* pCreature, unsigned long nIndex);
    int RemoveAttackBonus(CSWSItem* pItem, CSWItemProperty* pProperty,
                          CSWSCreature* pCreature, unsigned long nIndex);
    int RemoveAttackPenalty(CSWSItem* pItem, CSWItemProperty* pProperty,
                            CSWSCreature* pCreature, unsigned long nIndex);
    int RemoveAbilityBonus(CSWSItem* pItem, CSWItemProperty* pProperty,
                           CSWSCreature* pCreature, unsigned long nIndex);
    int RemoveACBonus(CSWSItem* pItem, CSWItemProperty* pProperty,
                      CSWSCreature* pCreature, unsigned long nIndex);
    int RemoveImprovedForceResistance(CSWSItem* pItem,
                                      CSWItemProperty* pProperty,
                                      CSWSCreature* pCreature,
                                      unsigned long nIndex);
    int ApplyImprovedSavingThrow(CSWSItem* pItem, CSWItemProperty* pProperty,
                                 CSWSCreature* pCreature, unsigned long nIndex,
                                 BOOL bLoading);
    int ApplyImprovedSavingThrowVsX(CSWSItem* pItem, CSWItemProperty* pProperty, CSWSCreature* pCreature, unsigned long nIndex, BOOL bLoading);
    int ApplyReducedSavingThrow(CSWSItem* pItem, CSWItemProperty* pProperty,
                                CSWSCreature* pCreature, unsigned long nIndex,
                                BOOL bLoading);
    int ApplyReducedSavingThrowVsX(CSWSItem* pItem, CSWItemProperty* pProperty, CSWSCreature* pCreature, unsigned long nIndex, BOOL bLoading);
    int RemoveChangedSavingThrow(int nSaveValue, CSWSItem* pItem,
                                 CSWItemProperty* pProperty,
                                 CSWSCreature* pCreature);
    int RemoveChangedSavingThrowVsX(int nSaveValue, CSWSItem* pItem, CSWItemProperty* pProperty, CSWSCreature* pCreature);
    int RemoveSpecialWalk(CSWSItem* pItem, CSWItemProperty* pProperty,
                          CSWSCreature* pCreature, unsigned long nIndex);
    int RemoveTrueSeeing(CSWSItem* pItem, CSWItemProperty* pProperty,
                         CSWSCreature* pCreature, unsigned long nIndex);
    int RemoveFreedomOfMovement(CSWSItem* pItem, CSWItemProperty* pProperty,
                                CSWSCreature* pCreature, unsigned long nIndex);
    int RemoveBonusFeat(CSWSItem* pItem, CSWItemProperty* pProperty,
                        CSWSCreature* pCreature, unsigned long nIndex);
    int RemoveDamageImmunity(CSWSItem* pItem, CSWItemProperty* pProperty,
                             CSWSCreature* pCreature, unsigned long nIndex);
    int RemoveDamagePenalty(CSWSItem* pItem, CSWItemProperty* pProperty,
                            CSWSCreature* pCreature, unsigned long nIndex);
    int RemoveDamageReduction(CSWSItem* pItem, CSWItemProperty* pProperty,
                              CSWSCreature* pCreature, unsigned long nIndex);
    int RemoveDamageResistance(CSWSItem* pItem, CSWItemProperty* pProperty,
                               CSWSCreature* pCreature, unsigned long nIndex);
    int RemoveDamageVulnerability(CSWSItem* pItem, CSWItemProperty* pProperty,
                                  CSWSCreature* pCreature,
                                  unsigned long nIndex);
    int RemoveDecreaseAbilityScore(CSWSItem* pItem, CSWItemProperty* pProperty,
                                   CSWSCreature* pCreature,
                                   unsigned long nIndex);
    int RemoveDecreaseAC(CSWSItem* pItem, CSWItemProperty* pProperty,
                         CSWSCreature* pCreature, unsigned long nIndex);
    int RemoveDecreaseSkillModifier(CSWSItem* pItem, CSWItemProperty* pProperty,
                                    CSWSCreature* pCreature,
                                    unsigned long nIndex);
    int RemoveImmunity(CSWSItem* pItem, CSWItemProperty* pProperty,
                       CSWSCreature* pCreature, unsigned long nIndex);
    int RemoveSkillBonus(CSWSItem* pItem, CSWItemProperty* pProperty,
                         CSWSCreature* pCreature, unsigned long nIndex);
    int RemoveRegeneration(CSWSItem* pItem, CSWItemProperty* pProperty,
                           CSWSCreature* pCreature, unsigned long nIndex);
    int RemoveBlasterBoltDeflectionIncrease(CSWSItem* pItem,
                                            CSWItemProperty* pProperty,
                                            CSWSCreature* pCreature,
                                            unsigned long nIndex);
    int RemoveBlasterBoltDeflectionDecrease(CSWSItem* pItem,
                                            CSWItemProperty* pProperty,
                                            CSWSCreature* pCreature,
                                            unsigned long nIndex);
    int RemoveDisguise(CSWSItem* pItem, CSWItemProperty* pProperty,
                       CSWSCreature* pCreature, unsigned long nIndex);
    int RemoveImprovedSavingThrow(CSWSItem* pItem, CSWItemProperty* pProperty,
                                  CSWSCreature* pCreature,
                                  unsigned long nIndex);
    int RemoveImprovedSavingThrowVsX(CSWSItem* pItem, CSWItemProperty* pProperty, CSWSCreature* pCreature, unsigned long nIndex);
    int RemoveReducedSavingThrow(CSWSItem* pItem, CSWItemProperty* pProperty,
                                 CSWSCreature* pCreature, unsigned long nIndex);
    int RemoveReducedSavingThrowVsX(CSWSItem* pItem, CSWItemProperty* pProperty, CSWSCreature* pCreature, unsigned long nIndex);
    int ApplyImprovedEvasion(CSWSItem* pItem, CSWItemProperty* pProperty, CSWSCreature* pCreature, unsigned long nIndex, BOOL bLoading);
    int RemoveImprovedEvasion(CSWSItem* pItem, CSWItemProperty* pProperty, CSWSCreature* pCreature, unsigned long nIndex);

    int RemoveLight(CSWSItem* pItem, CSWItemProperty* pProperty,
                    CSWSCreature* pCreature, unsigned long nIndex);

    ITEM_PROPERTY_APPLY* m_pApplyItemProperty;
    ITEM_PROPERTY_REMOVE* m_pRemoveItemProperty;
};

class CSWSItem;
class CSWSCreature;
class CSWItemProperty;

#endif
