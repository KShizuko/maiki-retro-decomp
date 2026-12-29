#define	_ALLOW_KEYWORD_MACROS
#include "CppUnitTest.h"
#include <windows.h>
#include <assert.h>
#include <string.h>
#include <string>
#include <vector>
#include <deque>
#include <list>
#include <map>
#include <set>
#include <algorithm>
#define	private		public
#define	protected	public
#include "Socket.h"
#undef	protected
#undef	private
#define	protected	public
#include "EncryptServer.h"
#undef	protected

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace
{
	typedef	CLoginSocket::ENCRYPTCLIENT				ClientCipher;
	typedef	CEncryptServer<0xa61fce5e, 0x443ffc04>	ServerCipher;

	void	Fill(unsigned char* buf, int n) { for(int i = 0; i < n; i++) buf[i] = (unsigned char)(i * 131 + 7); }
}

TEST_CLASS(EncryptClient_tests)
{
public:
	TEST_METHOD(TheKeyTablesAgree)
	{
		ClientCipher	c;
		ServerCipher	s;
		Assert::AreEqual(0, memcmp(c.m_cGlobalEncrypt.m_bufEncrypt1, s.m_cGlobalEncrypt.m_bufEncrypt1, 256), L"table 1");
		Assert::AreEqual(0, memcmp(c.m_cGlobalEncrypt.m_bufEncrypt2, s.m_cGlobalEncrypt.m_bufEncrypt2, 256), L"table 2");
		Assert::AreEqual((int)0x1F, (int)c.m_cGlobalEncrypt.m_bufEncrypt1[0], L"first of table 1");
		Assert::AreEqual((int)0x3F, (int)c.m_cGlobalEncrypt.m_bufEncrypt2[0], L"first of table 2");
	}

	TEST_METHOD(ClientToServerRoundTrip)
	{
		ClientCipher	send;
		ServerCipher	recv;
		unsigned char	buf[1500], orig[1500];
		Fill(orig, sizeof(orig));
		memcpy(buf, orig, sizeof(buf));
		int	parts[] = { 52, 28, 300, 1, 700, 419 };
		int	at = 0;
		for(int k = 0; k < 6; k++) { send.Encrypt(buf + at, parts[k]); at += parts[k]; }
		Assert::AreNotEqual(0, memcmp(buf, orig, sizeof(buf)));
		recv.Encrypt(buf, sizeof(buf));
		Assert::AreEqual(0, memcmp(buf, orig, sizeof(buf)));
	}

	TEST_METHOD(ServerToClientRoundTrip)
	{
		ServerCipher	send;
		ClientCipher	recv;
		unsigned char	buf[600], orig[600];
		Fill(orig, sizeof(orig));
		memcpy(buf, orig, sizeof(buf));
		send.Encrypt(buf, sizeof(buf));
		recv.Encrypt(buf, 100);
		recv.Encrypt(buf + 100, 500);
		Assert::AreEqual(0, memcmp(buf, orig, sizeof(buf)));
	}

	TEST_METHOD(ChangeCodeKeepsThemTogether)
	{
		ClientCipher	send;
		ServerCipher	recv;
		DWORD	dwData = 0x12345678 ^ 0x4321;
		send.ChangeCode(dwData);
		recv.ChangeCode(dwData);
		unsigned char	buf[400], orig[400];
		Fill(orig, sizeof(orig));
		memcpy(buf, orig, sizeof(buf));
		send.Encrypt(buf, sizeof(buf));
		recv.Encrypt(buf, sizeof(buf));
		Assert::AreEqual(0, memcmp(buf, orig, sizeof(buf)));
		ClientCipher	plain;
		unsigned char	a[16] = { 0 }, b[16] = { 0 };
		ClientCipher	changed;
		changed.ChangeCode(dwData);
		plain.Encrypt(a, 16);
		changed.Encrypt(b, 16);
		Assert::AreNotEqual(0, memcmp(a, b, 16));
	}

	TEST_METHOD(EncryptWithoutMoveLeavesThePosition)
	{
		ClientCipher	c;
		unsigned char	a[8] = { 0 }, b[8] = { 0 };
		c.Encrypt(a, 8, false);
		c.Encrypt(b, 8);
		Assert::AreEqual(0, memcmp(a, b, 8));
	}
};
