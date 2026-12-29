#define	_ALLOW_KEYWORD_MACROS
#include "CppUnitTest.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <windows.h>
#include <stddef.h>
#include "define.h"
#define	private		public
#define	protected	public
#include "AllMsg.h"
#include "MsgAccount_A.h"
#include "MsgConnect_A.h"
#include "MsgFee_A.h"
#include "MsgLogin_A.h"
#include "MsgQueryFee_A.h"
#undef	protected
#undef	private

#define	BODY(C)		C::MSG_Info

static_assert(sizeof(BODY(CMsgLogin)) == 36 && offsetof(BODY(CMsgLogin), szAccount) == 4 && offsetof(BODY(CMsgLogin), szPassword) == 20, "");
static_assert(sizeof(BODY(CMsgConnect)) == 24 && offsetof(BODY(CMsgConnect), dwData) == 4 && offsetof(BODY(CMsgConnect), szInfo) == 8, "");
static_assert(sizeof(BODY(CMsgRegister)) == 60 && offsetof(BODY(CMsgRegister), idAccount) == 48 && offsetof(BODY(CMsgRegister), unData) == 56 && offsetof(BODY(CMsgRegister), cFat) == 59, "");
static_assert(sizeof(BODY(CMsgTime)) == 1, "");
static_assert(sizeof(BODY(CMsgAiNpcInfo)) == 32 && offsetof(BODY(CMsgAiNpcInfo), usPosX) == 20 && offsetof(BODY(CMsgAiNpcInfo), ucOwnerType) == 28, "");
static_assert(sizeof(BODY(CMsgTalk)) == 16 && offsetof(BODY(CMsgTalk), szBuf) == 12, "");

static_assert(sizeof(BODY(CMsgAccount_A)) == 52 && offsetof(BODY(CMsgAccount_A), szPassword) == 20 && offsetof(BODY(CMsgAccount_A), szServer) == 36, "");
static_assert(sizeof(BODY(CMsgConnect_A)) == 28 && offsetof(BODY(CMsgConnect_A), idAccount) == 4 && offsetof(BODY(CMsgConnect_A), dwData) == 8 && offsetof(BODY(CMsgConnect_A), szInfo) == 12, "");
static_assert(sizeof(BODY(CMsgFee_A)) == 12 && offsetof(BODY(CMsgFee_A), ucType) == 8, "");
static_assert(sizeof(BODY(CMsgLogin_A)) == 32 && offsetof(BODY(CMsgLogin_A), usVersion) == 12 && offsetof(BODY(CMsgLogin_A), szUserName) == 14, "");
static_assert(sizeof(BODY(CMsgQueryFee_A)) == 20 && offsetof(BODY(CMsgQueryFee_A), nTime) == 12 && offsetof(BODY(CMsgQueryFee_A), ucType) == 16, "");
