#pragma once

#include "generic.h"

/* WinNT.h: typedef PVOID HANDLE; */
typedef generic * mutex_handle;




/// <summary>
/// Создаёт безымянный мьютекс Windows.
/// В случае ошибки возвращает null.
/// </summary>
mutex_handle mutex_create(bool initial_owner = false, bool executing_of_error = false);




/// <summary>
/// Закрывает мьютекс
/// </summary>
bool mutex_close(mutex_handle mutex, bool executing_of_error = false);




#if !defined(infinite)
	/* WinBase.h: #define INFINITE 0xFFFFFFFF */
	#define infinite (0xFFFFFFFF)
#endif




/// <summary>
/// Результат занятия мьютекса
/// </summary>
/// 
/// <remarks>
/// Только три возможных значения
/// </remarks>
enum mutex_acquire_result
{
	/// <summary>
	/// Мьютекс успешно занят
	/// </summary>
	mutex_acquire_success = 5,




	/// <summary>
	/// Мьютекс не занят по причине таймаута
	/// </summary>
	mutex_acquire_timeout = 9999,




	/// <summary>
	/// Мьютекс не занят по причине ошибки
	/// </summary>
	mutex_acquire_error = 66
};




/// <summary>
/// Занимает мьютекс.
/// timeout - таймаут в миллисекундах или infinite.
/// Возвращает mutex_acquire_result.
/// </summary>
mutex_acquire_result mutex_acquire(mutex_handle mutex, const uint32 timeout = infinite, bool executing_of_error = false);




/// <summary>
/// Освобождает мьютекс
/// </summary>
bool mutex_release(mutex_handle mutex, bool executing_of_error = false);
