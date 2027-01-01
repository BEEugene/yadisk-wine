/* wintrust_stub.c — заглушка wintrust.dll для префикса, где ставится Яндекс.Диск.
 *
 * Полное покрытие экспортов wintrust.dll (список с нативной Win7 SP1), чтобы загрузчик
 * Wine не подставлял crash-stub ни к одной функции. WinVerifyTrust всегда отвечает S_OK
 * (проверка Authenticode-подписей отключена во всём префиксе), остальные экспорты —
 * безопасные no-op через gen0, развешанные алиасами в wintrust.def. */
#include <windows.h>


LONG WINAPI gen0(void) { return 0; }

BOOL WINAPI CryptCATAdminAcquireContext(void **a, GUID *b, DWORD c) { (void)b;(void)c; if (a) *a = (void *)1; return TRUE; }
BOOL WINAPI CryptCATAdminCalcHashFromFileHandle(void *h, DWORD *n, unsigned char *buf, DWORD f) { (void)h;(void)buf;(void)f; if (n) *n = 0; return FALSE; }
void *WINAPI CryptCATAdminEnumCatalogFromHash(void *a, unsigned char *b, DWORD c, DWORD d, void **e) { (void)a;(void)b;(void)c;(void)d;(void)e; return NULL; }
void *WINAPI WTHelperGetProvCertFromChain(void *a, DWORD b) { (void)a;(void)b; return (void *)1; }
void *WINAPI WTHelperGetProvPrivateDataFromChain(void *a, GUID *b) { (void)a;(void)b; return (void *)1; }
void *WINAPI WTHelperGetProvSignerFromChain(void *a, DWORD b, BOOL c, BOOL d) { (void)a;(void)b;(void)c;(void)d; return (void *)1; }
void *WINAPI WTHelperProvDataFromStateData(void *a) { (void)a; return (void *)1; }
HRESULT WINAPI WinVerifyTrust(HWND a, GUID *b, void *c) { (void)a;(void)b;(void)c; return 0; }
HRESULT WINAPI WinVerifyTrustEx(HWND a, GUID *b, void *c) { (void)a;(void)b;(void)c; return 0; }
BOOL WINAPI WintrustAddActionID(GUID *a, DWORD b, void *c) { (void)a;(void)b;(void)c; return TRUE; }
void WINAPI WintrustGetRegPolicyFlags(DWORD *p) { if (p) *p = 0x000003ff; }
BOOL WINAPI WintrustLoadFunctionPointers(GUID *a, void *b) { (void)a;(void)b; return FALSE; }
BOOL WINAPI WintrustRemoveActionID(GUID *a) { (void)a; return TRUE; }
BOOL WINAPI WintrustSetRegPolicyFlags(DWORD f) { (void)f; return TRUE; }