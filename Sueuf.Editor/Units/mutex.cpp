#include "mutex.h"

#include "generic.h"
#include "errors.h"

namespace Windows {
	#include "targetver.h"
	#include <windows.h>
}




mutex_handle
mutex_create(bool initial_owner, bool executing_of_error)
{
	Windows::HANDLE Мьютекс = Windows::CreateMutexW(
		null,			// [in, optional] LPSECURITY_ATTRIBUTES lpMutexAttributes
		initial_owner,	// [in]           BOOL                  bInitialOwner
		null			// [in, optional] LPCWSTR               lpName
	);

	if (Мьютекс == null)
	{
		if (executing_of_error == false)
		{
			error_last();

			error(L"mutex_create() - error in CreateMutexW()");
		}

		return null;
	}




	return Мьютекс;
}




bool
mutex_close(mutex_handle mutex, bool executing_of_error)
{
	if (mutex == null)
	{
		return true;
	}




	Windows::BOOL Результат = Windows::CloseHandle(mutex);

	if (Результат)
	{
		return true;
	}




	if (executing_of_error == false)
	{
		error_last();

		error("mutex_close() - error in Windows::CloseHandle()");
	}

	return false;
}




/*	The same with WAIT_OBJECT_0 that can not be used because of type DWORD inside macro.
	WinBase.h: #define WAIT_OBJECT_0 ((STATUS_WAIT_0 ) + 0 )
	WinNT.h: #define STATUS_WAIT_0 ((DWORD)0x00000000L)
*/
#define wait_object_0 (0)




/*	WinBase.h: #define WAIT_ABANDONED ((STATUS_ABANDONED_WAIT_0 ) + 0 )

	0x00000080
	STATUS_ABANDONED_WAIT_0
*/
#define wait_abandoned (0x00000080)




/*	WinBase.h: #define WAIT_FAILED ((DWORD)0xFFFFFFFF)
*/
#define wait_failed (0xFFFFFFFF)




mutex_acquire_result
mutex_acquire(mutex_handle mutex, const uint32 timeout, bool executing_of_error)
{
	Windows::DWORD Результат = Windows::WaitForSingleObject(
		mutex,	// [in] HANDLE hHandle
		timeout	// [in] DWORD  dwMilliseconds
	);

	if (Результат == wait_object_0)
	{
		return mutex_acquire_success;
	}

	if (Результат == WAIT_TIMEOUT)
	{
		return mutex_acquire_timeout;
	}

	if (Результат == wait_abandoned)
	{
		if (executing_of_error == false)
		{
			error(L"mutex_acquire() - WaitForSingleObject() возвратила WAIT_ABANDONED");
		}

		return mutex_acquire_error;
	}

	if (Результат == wait_failed)
	{
		if (executing_of_error == false)
		{
			error_last();

			error(L"mutex_acquire() - WaitForSingleObject() возвратила WAIT_FAILED");
		}

		return mutex_acquire_error;
	}




	if (executing_of_error == false)
	{
		error_uint64(L"mutex_acquire() - WaitForSingleObject() возвратила что-то неизвестное. Результат = ", Результат);
	}

	return mutex_acquire_error;
}




bool
mutex_release(mutex_handle mutex, bool executing_of_error)
{
	Windows::BOOL Результат = Windows::ReleaseMutex
	(
		mutex	// [in] HANDLE hMutex
	);

	if (Результат)
	{
		return true;
	}




	if (executing_of_error == false)
	{
		error_last();

		error(L"mutex_release() - ReleaseMutex() возвратила FALSE");
	}

	return false;
}
