#include <string.h>
#include <stdio.h>
#include <stdlib.h>

namespace Windows
{
	#include "targetver.h"
	#include <windows.h>
}

#include "generic.h"
#include "errors.h"
#include "memory.h"
#include "strings.h"
#include "executable.h"




static
executable *
Общий_Экземпляр = null;




/// <summary>
/// Находит длину пути
/// </summary>
static
bool
Найти_Длину_Пути(uint32 * Длина_В_Символах, bool executing_of_error)
{
	if (Длина_В_Символах == null)
	{
		if (executing_of_error == false)
		{
			error(L"executable::Найти_Длину_Пути() - Длина_В_Символах == null");
		}

		return false;
	}




	wchar_t * Буфер_MAX_PATH = null;

	wchar_t * Буфер_32767 = null;

	bool Результат = false;




	do
	{
		// Сначала с буфером MAX_PATH

		uint32 Длина_Буфера_В_Символах = MAX_PATH;

		Буфер_MAX_PATH = (wchar_t *)memory_allocate(Длина_Буфера_В_Символах * sizeof(wchar_t), executing_of_error);

		if (Буфер_MAX_PATH == null)
		{
			if (executing_of_error == false)
			{
				error_uint64(L"executable::Найти_Длину_Пути() - ошибка в memory_allocate(). Длина_Буфера_В_Символах = ", Длина_Буфера_В_Символах);
			}

			break;
		}




		uint32 Длина_Пути_В_Символах = Windows::GetModuleFileNameW
		(
			null,						// [in, optional] HMODULE hModule
			Буфер_MAX_PATH,				// [out] LPWSTR lpFilename
			Длина_Буфера_В_Символах		// [in] DWORD nSize
		);

		if (Длина_Пути_В_Символах == 0)
		{
			if (executing_of_error == false)
			{
				error_last();

				error(L"executable::Найти_Длину_Пути() - ошибка в Windows::GetModuleFileNameW() - 1");
			}

			break;
		}




		if (Длина_Пути_В_Символах <= Длина_Буфера_В_Символах - 1)
		{
			*Длина_В_Символах = Длина_Пути_В_Символах;

			Результат = true;

			break;
		}




		// Теперь с буфером 32767

		Длина_Буфера_В_Символах = 32767 + 1;

		Буфер_32767 = (wchar_t *)memory_allocate(Длина_Буфера_В_Символах * sizeof(wchar_t), executing_of_error);

		if (Буфер_32767 == null)
		{
			if (executing_of_error == false)
			{
				error_uint64(L"executable::Найти_Длину_Пути() - ошибка в memory_allocate(). Длина_Буфера_В_Символах = ", Длина_Буфера_В_Символах);
			}

			break;
		}




		Длина_Пути_В_Символах = Windows::GetModuleFileNameW
		(
			null,						// [in, optional] HMODULE hModule
			Буфер_32767,				// [out] LPWSTR lpFilename
			Длина_Буфера_В_Символах		// [in] DWORD nSize
		);

		if (Длина_Пути_В_Символах == 0)
		{
			if (executing_of_error == false)
			{
				error_last();

				error(L"executable::Найти_Длину_Пути() - ошибка в Windows::GetModuleFileNameW() - 2");
			}

			break;
		}




		if (Длина_Пути_В_Символах <= Длина_Буфера_В_Символах - 1)
		{
			*Длина_В_Символах = Длина_Пути_В_Символах;

			Результат = true;

			break;
		}

	} while(false);




	if (Буфер_MAX_PATH != null)
	{
		memory_free
		(
			Буфер_MAX_PATH,			// generic * address
			false,					// const bool erase
			executing_of_error		// bool executing_of_error
		);
	}

	if (Буфер_32767 != null)
	{
		memory_free
		(
			Буфер_32767,			// generic * address
			false,					// const bool erase
			executing_of_error		// bool executing_of_error
		);
	}




	return Результат;
}




executable *
executable_get(bool executing_of_error)
{
	if (Общий_Экземпляр != null)
	{
		return Общий_Экземпляр;
	}




	executable * Экземпляр = null;

	bool Результат = false;




	do
	{
		uint32 Длина_Пути_В_Символах;

		if (Найти_Длину_Пути(&Длина_Пути_В_Символах, executing_of_error) == false)
		{
			if (executing_of_error == false)
			{
				error(L"executable_get() - ошибка в Найти_Длину_Пути()");
			}

			break;
		}




		uint32 Длина_Буфера_В_Символах = Длина_Пути_В_Символах + 1;




		const uint Общая_Длина = sizeof(executable)
							   + Длина_Буфера_В_Символах * sizeof(wchar_t)	// path
							   + Длина_Буфера_В_Символах * sizeof(wchar_t)	// folder
							   + Длина_Буфера_В_Символах * sizeof(wchar_t)	// name
							   + Длина_Буфера_В_Символах * sizeof(wchar_t)	// extension
							   + Длина_Буфера_В_Символах * sizeof(wchar_t);	// name_without_extension




		byte * Общий_Блок_Памяти = memory_allocate(Общая_Длина, executing_of_error);

		if (Общий_Блок_Памяти == null)
		{
			if (executing_of_error == false)
			{
				error_uint64(L"executable_get() - error in memory_allocate(). Общая_Длина = ", Общая_Длина);
			}

			break;
		}




		uint Смещение = 0;




		Экземпляр = (executable *)(Общий_Блок_Памяти + Смещение);

		Смещение += sizeof(executable);




		Экземпляр->path = (wchar_t *)(Общий_Блок_Памяти + Смещение);

		Смещение += Длина_Буфера_В_Символах * sizeof(wchar_t);




		Экземпляр->folder = (wchar_t *)(Общий_Блок_Памяти + Смещение);

		Смещение += Длина_Буфера_В_Символах * sizeof(wchar_t);




		Экземпляр->name = (wchar_t *)(Общий_Блок_Памяти + Смещение);

		Смещение += Длина_Буфера_В_Символах * sizeof(wchar_t);




		Экземпляр->extension = (wchar_t *)(Общий_Блок_Памяти + Смещение);

		Смещение += Длина_Буфера_В_Символах * sizeof(wchar_t);




		Экземпляр->name_without_extension = (wchar_t *)(Общий_Блок_Памяти + Смещение);

		Смещение += Длина_Буфера_В_Символах * sizeof(wchar_t);




		Экземпляр->path[0] = 0;

		Экземпляр->folder[0] = 0;

		Экземпляр->name[0] = 0;

		Экземпляр->extension[0] = 0;

		Экземпляр->name_without_extension[0] = 0;




		Длина_Пути_В_Символах = Windows::GetModuleFileNameW
		(
			null,						// [in, optional] HMODULE hModule
			Экземпляр->path,			// [out] LPWSTR lpFilename
			Длина_Буфера_В_Символах		// [in] DWORD nSize
		);

		if (Длина_Пути_В_Символах == 0)
		{
			if (executing_of_error == false)
			{
				error_last();

				error(L"executable_get() - ошибка в Windows::GetModuleFileNameW()");
			}

			break;
		}

		if (Длина_Пути_В_Символах >= Длина_Буфера_В_Символах)
		{
			if (executing_of_error == false)
			{
				error_last();

				error(L"executable_get() - Длина_Пути_В_Символах >= Длина_Буфера_В_Символах - так быть не должно");
			}

			break;
		}




		// На всякий случай, финализируем строку нулём
		Экземпляр->path[Длина_Пути_В_Символах] = 0;




		// Копируем путь в папку

		if (!wchar_t_append(Экземпляр->folder, Длина_Буфера_В_Символах, Экземпляр->path, executing_of_error))
		{
			if (executing_of_error == false)
			{
				error(L"executable_get() - error in wchar_t_append() - 1");
			}

			break;
		}




		int32 Индекс = (int32)Длина_Пути_В_Символах;

		while (--Индекс >= 0)
		{
			if (Экземпляр->folder[Индекс] == '\\')
			{
				break;
			}
		}

		if (Индекс < 0)
		{
			if (executing_of_error == false)
			{
				error(L"executable_get() - strange: it is not possible to find \"\\\" in the path returned by Windows::GetModuleFileNameW() = \"", Экземпляр->folder, L"\"");
			}

			break;
		}




		// Copy name of executable

		if (!wchar_t_append(Экземпляр->name, Длина_Буфера_В_Символах, Экземпляр->folder + Индекс + 1, executing_of_error))
		{
			if (executing_of_error == false)
			{
				error(L"executable_get() - error in wchar_t_append() - 2");
			}

			break;
		}




		// Завершаем папку после слэша
		Экземпляр->folder[Индекс + 1] = 0;




		if (!wchar_t_append(Экземпляр->name_without_extension, Длина_Буфера_В_Символах, Экземпляр->name, executing_of_error))
		{
			if (executing_of_error == false)
			{
				error(L"executable_get() - error in wchar_t_append() - 3");
			}

			break;
		}




		// Ищем последнюю точку в имени файла
		wchar_t * Указатель_На_Последнюю_Точку = wcsrchr(Экземпляр->name_without_extension, L'.');

		// Если точка в имени файла присутствует
		if (Указатель_На_Последнюю_Точку != null)
		{
			if (!wchar_t_append(Экземпляр->extension, Длина_Буфера_В_Символах, Указатель_На_Последнюю_Точку, executing_of_error))
			{
				if (executing_of_error == false)
				{
					error(L"executable_get() - error in wchar_t_append() - 4");
				}

				break;
			}

			*Указатель_На_Последнюю_Точку = 0;
		}




		Общий_Экземпляр = Экземпляр;

		Результат = true;

	} while(false);




	if (Результат == false)
	{
		if (Экземпляр != null)
		{
			memory_free
			(
				Экземпляр,				// generic * address
				false,					// const bool erase
				executing_of_error		// bool executing_of_error
			);
		}

		return null;
	}




	return Общий_Экземпляр;
}
