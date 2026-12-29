#ifndef	LOCALENCRYPT_H
#define	LOCALENCRYPT_H

bool		SaveUserName(LPCTSTR szUserName);

bool		GetUserName(char* buf16);

bool		SavePassword(LPCTSTR szPassword);

bool		GetPassword(char* buf16);

#endif