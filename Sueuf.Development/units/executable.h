#pragma once

#include "generic.h"




/// <summary>
/// Исполнимый файл
/// </summary>
/// 
/// <remarks>
/// Данные об исполнимом файле, в котором находится код
/// </remarks>
class executable
{
	/// <summary>
	/// Полный путь
	/// </summary>
	public: wchar_t * path;




	/// <summary>
	/// Папка, содержащая исполнимый файл, со слэшем на конце
	/// </summary>
	public: wchar_t * folder;




	/// <summary>
	/// Имя файла
	/// </summary>
	public: wchar_t * name;




	/// <summary>
	/// Расширение файла вместе с точкой
	/// </summary>
	public: wchar_t * extension;




	/// <summary>
	/// Имя файла без расширения
	/// </summary>
	public: wchar_t * name_without_extension;
};




/// <summary>
/// Возвращает executable.
/// В случае ошибки возвращает null.
/// </summary>
/// 
/// <remarks>
/// Создаёт экземпляр класса executable и сохраняет указатель на него в статической переменной.
/// При последующих вызовах возвращает ранее сохранённый экземпляр.
/// 
/// Освобождение этого экземпляра не предусмотрено, поскольку усложняет использование.
/// Освобождение происходит при закрытии процесса.
/// </remarks>
executable * executable_get(bool executing_of_error = false);
