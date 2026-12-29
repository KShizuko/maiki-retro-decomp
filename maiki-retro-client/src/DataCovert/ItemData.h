#if !defined(AFX_ITEMDATA_H__B6A8F74E_31AA_46B4_BF3C_03AF450B1E90__INCLUDED_)
#define AFX_ITEMDATA_H__B6A8F74E_31AA_46B4_BF3C_03AF450B1E90__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "BaseFunc.h"
typedef struct
{
	unsigned int	uID;
	char			szName[_MAX_NAMESIZE];
	unsigned char	ucRequiredProfession;
	unsigned char	ucRequiredWeaponSkill;
	unsigned char	ucRequiredLevel;
	unsigned char	ucRequiredSex;
	unsigned short	usRequiredForce;
	unsigned short	usRequiredSpeed;
	unsigned short	usRequiredHealth;
	unsigned short	usRequiredSoul;
	unsigned char	ucMonopoly;
	unsigned short	usWeight;
	unsigned int	uPrice;
	int				uLuck;
	unsigned short	usMaxAttack;
	unsigned short	usMinAttack;
	short			usDefense;
	short			usDexterity;
	short			usDodge;
	short			sLife;
	short			sMana;
	unsigned short	usAmount;
	unsigned short	usAmountLimit;
	unsigned char	ucStatus;
	unsigned char	ucGem1;
	unsigned char	ucGem2;
	unsigned char	ucMagic1;
	unsigned char	ucMagic2;
	unsigned char	ucMagic3;
	unsigned short	usMagicAttack;
	unsigned short	usMagicDefence;
	unsigned short  usRange;
	unsigned short  usAttackSpeed;
	int				usHitarte;
	unsigned short  usTarget;
	char			szDesc[128];
}ItemTypeInfo;



class CItemData
{
public:
	CItemData();
	virtual ~CItemData();

private:
	DWORD	m_dwRecordAmount;
	OBJID*	m_pIDIndex;
	FILE*	m_fp;
private:
	BOOL	CreateIndexTable();
public:
	BOOL	GetItemTypeInfo(OBJID idType, ItemTypeInfo& infoItemType);
	void	Covert();
};

#endif
