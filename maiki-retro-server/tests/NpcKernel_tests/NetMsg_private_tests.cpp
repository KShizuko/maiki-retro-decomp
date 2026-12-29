#define	_ALLOW_KEYWORD_MACROS
#include "CppUnitTest.h"
#include "define.h"
#define	private	public
#include "AllMsg.h"
#undef	private
#include <stddef.h>

static_assert(sizeof(CMsgInteract::MSG_Info) == 24, "");
static_assert(sizeof(CMsgMagicEffect::MSG_Info) == 24 && offsetof(CMsgMagicEffect::MSG_Info, ucDir) == 12 && offsetof(CMsgMagicEffect::MSG_Info, ucEffectNum) == 13, "");
static_assert(sizeof(CMsgTalk::MSG_Info) == 16, "");
static_assert(sizeof(CMsgTeam::MSG_Info) == 8, "");
static_assert(sizeof(CMsgTeamMember::MSG_Info) == 144, "");
static_assert(sizeof(CMsgUserAttrib::MSG_Info) == 16, "");
static_assert(offsetof(CMsgInteract::MSG_Info, dwData) == 20, "");
static_assert(offsetof(CMsgTalk::MSG_Info, szBuf) == 12, "");
static_assert(offsetof(CMsgTeam::MSG_Info, idPlayer) == 4, "");
static_assert(offsetof(CMsgTeamMember::MSG_Info, setMember) == 4, "");
static_assert(offsetof(CMsgUserAttrib::MSG_Info, setUserAttrib) == 8, "");