// Win32 API declarations used by recovered source, with their real signatures.
//
// The game links these from KERNEL32/USER32 through the import address table:
// `__declspec(dllimport)` makes VC6 emit `call dword ptr [__imp__Name@N]`,
// which acceptance binds to the original IAT slot (manifests/imports.json).
// Only what recovered code uses is declared; types are the Win32 widths.
#ifndef RA2_SHARED_WIN32_API_HPP
#define RA2_SHARED_WIN32_API_HPP

#define WINAPI __stdcall
#define WIN32_IMPORT extern "C" __declspec(dllimport)

typedef void *HANDLE;
typedef int BOOL;
typedef unsigned long DWORD;
typedef unsigned short WORD;
typedef long LONG;
typedef const char *LPCSTR;
typedef void *LPVOID;
typedef const void *LPCVOID;

struct FILETIME { DWORD dwLowDateTime; DWORD dwHighDateTime; };
struct BY_HANDLE_FILE_INFORMATION {
    DWORD dwFileAttributes;
    FILETIME ftCreationTime;
    FILETIME ftLastAccessTime;
    FILETIME ftLastWriteTime;
    DWORD dwVolumeSerialNumber;
    DWORD nFileSizeHigh;
    DWORD nFileSizeLow;
    DWORD nNumberOfLinks;
    DWORD nFileIndexHigh;
    DWORD nFileIndexLow;
};

#define INVALID_HANDLE_VALUE ((HANDLE)-1)
#define GENERIC_READ 0x80000000u
#define GENERIC_WRITE 0x40000000u
#define FILE_SHARE_READ 1
#define FILE_SHARE_WRITE 2
#define CREATE_ALWAYS 2
#define OPEN_EXISTING 3
#define OPEN_ALWAYS 4
#define FILE_ATTRIBUTE_NORMAL 0x80
#define FILE_FLAG_SEQUENTIAL_SCAN 0x08000000
#define FILE_BEGIN 0
#define FILE_CURRENT 1
#define FILE_END 2

WIN32_IMPORT HANDLE WINAPI CreateFileA(LPCSTR name, DWORD access, DWORD share, void *security,
                                       DWORD disposition, DWORD flags, HANDLE templateFile);
WIN32_IMPORT BOOL WINAPI CloseHandle(HANDLE handle);
WIN32_IMPORT BOOL WINAPI DeleteFileA(LPCSTR name);
WIN32_IMPORT BOOL WINAPI ReadFile(HANDLE file, LPVOID buffer, DWORD size, DWORD *read, void *overlapped);
WIN32_IMPORT BOOL WINAPI WriteFile(HANDLE file, LPCVOID buffer, DWORD size, DWORD *written, void *overlapped);
WIN32_IMPORT DWORD WINAPI SetFilePointer(HANDLE file, LONG distance, LONG *distanceHigh, DWORD method);
WIN32_IMPORT DWORD WINAPI GetFileSize(HANDLE file, DWORD *sizeHigh);
WIN32_IMPORT DWORD WINAPI GetLastError(void);
WIN32_IMPORT BOOL WINAPI GetFileInformationByHandle(HANDLE file, BY_HANDLE_FILE_INFORMATION *info);
WIN32_IMPORT BOOL WINAPI FileTimeToDosDateTime(const FILETIME *time, WORD *dosDate, WORD *dosTime);
WIN32_IMPORT BOOL WINAPI DosDateTimeToFileTime(WORD dosDate, WORD dosTime, FILETIME *time);
WIN32_IMPORT BOOL WINAPI SetFileTime(HANDLE file, const FILETIME *created, const FILETIME *accessed,
                                     const FILETIME *written);

#endif
