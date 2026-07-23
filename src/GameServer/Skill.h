#pragma once
#include "pch.h"

#define GOBJPC_ABNORMAL_STATUS_ARR_SIZE		32

//sizeof = 92 (ctor)
//Confirm by sub_59E8F0
#pragma pack(push, 1)
struct sSkillPreEngageData
{
#define ADHOC_PADDING 92 - 16

public:
    REMODEL_DECLARE_VIRTUAL_NOIMPL_DCTOR(sSkillPreEngageData);
    int nUnk1; //1
    int nSkillID;
    int nInstanceID;
    //REMODEL_PAD_TO_END(sSkillPreEngageData, pad, 92);
    //at 0x4C -> byte option
    //... th ere are more
    char pad[ADHOC_PADDING];
};
#pragma pack(pop)

//sizeof = 124

#pragma pack(push, 1)
struct sSkillActorData
{
public:
    REMODEL_DECLARE_VIRTUAL_NOIMPL_DCTOR(sSkillActorData);
    DWORD dwUnk_0x04;
    void* pSkillData;
    char pad[124 - 12];
};

#pragma pack(pop)

//size 0x6C start at CGObjPC + 0xD3C, instances (32 in total?)
#pragma pack(push, 1)
struct sAbnormalStatus
{
	void* ptr;
	char pad1[4];
	DWORD dwMask;
	DWORD dwDuration;
	char pad2[80]; //76 ?
	BOOL bIsActive;
	char pad3[12]; //16
};
#pragma pack(pop)

//WARNING: Prolly, invalid size ! But ok to read
//seem to be 0x648, pad 0x28 ?
#pragma pack(push, 1)
struct sSkillData
{
#define ADHOC_PADDING 0x648 - 0x28

    BOOL bService;
    int nSkillID;
    int nMasteryID;
    std::string strCodeName;

    char pad[ADHOC_PADDING];
};
#pragma pack(pop)


//size = 36
#pragma pack(push, 1)
struct sSkillActor
{
public:
    REMODEL_DECLARE_VIRTUAL_NOIMPL_DCTOR(sSkillActor);

    DWORD dwUnk_0x04;
    DWORD dwUnk_0x08;
    DWORD dwUnk_0x0C;
    DWORD dwUnk_0x10;
    sSkillPreEngageData* pPreEngageData;
    sSkillActorData* pActorData;
    DWORD dwUnk_0x1C;
    DWORD dwUnk_0x20;
};
#pragma pack(pop)


/* basically indexes for arrStatus, removing it also..
enum BadEffectBitMask : uint
{
    None = 0,
    Frozen = 2 ^ 0,
    Frostbitten = 2 ^ 1,
    Shocked = 2 ^ 2,
    Burnt = 2 ^ 3,
    Poisoned = 2 ^ 4,
    //All effects below carry an extra byte for effect level
    Zombie = 2 ^ 5,
    Sleep = 2 ^ 6,
    Bind = 2 ^ 7,
    Dull = 2 ^ 8,
    Fear = 2 ^ 9,
    ShortSighted = 2 ^ 10,
    Bleed = 2 ^ 11,
    Petrify = 2 ^ 12,
    Darkness = 2 ^ 13,
    Stunned = 2 ^ 14,
    Disease = 2 ^ 15,
    Confusion = 2 ^ 16,
    Decay = 2 ^ 17,
    Weak = 2 ^ 18,
    Impotent = 2 ^ 19,
    Division = 2 ^ 20,
    Panic = 2 ^ 21,
    Combustion = 2 ^ 22,
    Hidden = 2 ^ 23,
    //Bits 24-31 are unused yet
}
*/

//; Reset stun under some weird conditions hh(nop for stun effect removal fix)
//00593C4F | 8DB3 300D0000 | LEA ESI, DWORD PTR DS : [EBX + D30] | esi : &"üY¯", [ebx + D30] : &"°éM"
//00593C55 | B2 0E | MOV DL, E | 14 (effect of stun) ? ? ?
//00593C57 | E8 041AF1FF | CALL sr_gameserver.4A5660 |

//I know, atm kinda weird.. will improve later :)
//Such class kinda does not exist @ jmx code.. it's just ours.. it's vital to not add any 
//vars to this class.
#pragma pack(push, 1)
class CAbnormalStatusStorage
{
public:
	sAbnormalStatus arrStatus[GOBJPC_ABNORMAL_STATUS_ARR_SIZE];

	bool HasActiveStatus() const;
	bool TryGetStatusByMask(DWORD dwMask, sAbnormalStatus& res) const;
	bool IsStatusActiveByIndex(int nIndex) const;
};
#pragma pack(pop)