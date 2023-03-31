#define _CRT_SECURE_NO_WARNINGS
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <errno.h>

#include "generic.h"
#include "errors.h"
#include "strings.h"
#include "sockets.h"

#pragma comment(lib, "Ws2_32.lib")

namespace Windows {
	#include <winsock2.h>
	#include <ws2tcpip.h>
}

/*	The same with Windows::INVALID_SOCKET that can not be used because of type SOCKET inside macro.
	You need previous cast to (sint) because type "socket_handle" is unsigned.
*/
#define invalid_socket ((socket_handle)(sint)(-1))

/*	Improvement for better readability of code.
	Instead of "INVALID_SOCKET" that scares by name "INVALID", we will use usual "null".
	So, instead of checking: if(socket == invalid_socket), you can check simply: if(!socket).

	Realization of functions becomes a little bit more complicated, but other modules will use
	more friendly interface.
*/

/*	It seems, Windows::socket() can return 0 as socket's descriptor.
	Let's swap this 0 with value "invalid_socket".

	You have to use this swap function as LAYER between interface functions of this module and Windows functions.

	You have to call it before returning descriptor value from Windows function,
	and do the same swap for incoming descriptors before calling Windows function.
*/

/* Microsoft Visual Studio x86-64 */
#if defined(_M_AMD64)
	/* Realization in assembler module */
extern "C" socket_handle socket_swap_handle(const socket_handle socket);
#else
extern "C"
socket_handle
socket_swap_handle(const socket_handle socket){
	if(socket == null) return invalid_socket;
	if(socket == invalid_socket) return null;
	return socket;
}
#endif




static
bool
initialized = false;





bool
sockets_initialize(){
	if(initialized) return true;

	Windows::WSADATA wsadata;
	int wsa_result = Windows::WSAStartup(0x0202, &wsadata);
	if(wsa_result == 0){
		initialized = true;
		return true;
	}

	error_wsa();
	error("sockets_initialize() - error in Windows::WSAStartup()");
	return false;
}





bool
sockets_release(){
	if(!initialized) return true;

	int wsa_result = Windows::WSACleanup();
	if(wsa_result == 0){
		initialized = false;
		return true;
	}

	error_wsa();
	error("sockets_release() - error in Windows::WSACleanup()");
	return false;
}





socket_handle
socket_create(const address_family family, const socket_type type, const socket_protocol protocol){
	socket_handle result = Windows::socket(family, type, protocol);

	if(result == invalid_socket){
		error_wsa();
		error("socket_create() - error in Windows::socket()");
		return null;
	}

	return socket_swap_handle(result);
}





bool
socket_close(socket_handle socket){
	if(!socket) return true;

	/* Do it after checking socket by interface rules */
	socket = socket_swap_handle(socket);

	int result = Windows::closesocket(socket);
	if(!result) return true;

	error_wsa();
	error("socket_close() - error in Windows::closesocket()");
	return false;
}





bool
socket_bind(socket_handle socket, const uint32 address, const uint16 port){
	socket = socket_swap_handle(socket);

	struct Windows::sockaddr_in structure;
	structure.sin_family = AF_INET;
	structure.sin_addr.S_un.S_addr = address;
	structure.sin_port = port;
	*(uint64 *)structure.sin_zero = 0;

	int result = Windows::bind(socket, (struct Windows::sockaddr *)&structure, sizeof(structure));
	if(result == 0) return true;

	error_wsa();
	error("socket_bind() - error in Windows::bind()");
	return false;
}





bool
socket_listen(socket_handle socket, const uint32 back_log) {
    socket = socket_swap_handle(socket);

    int result = Windows::listen(socket, back_log);
    if (result == 0) return true;

    error_wsa();
    error("socket_listen() - error in Windows::listen()");
    return false;
}





socket_handle
socket_accept(socket_handle socket) {
    socket = socket_swap_handle(socket);

    Windows::SOCKET Подключившийся_Сокет = Windows::accept(socket, null, null);

    if (Подключившийся_Сокет == invalid_socket) {
        error_wsa();
        error(L"socket_accept() - Ошибка при вызове Windows::accept()");

        return null;
    }

    return socket_swap_handle(Подключившийся_Сокет);
}




bool
socket_disconnect(socket_handle socket) {
    socket = socket_swap_handle(socket);

    int Результат = Windows::shutdown(
        socket,
        SD_BOTH
    );

    if(Результат == 0)
    {
        return true;
    }

    if (Результат == SOCKET_ERROR)
    {
        error_wsa();
        error(L"socket_disconnect() - Ошибка при вызове Windows::shutdown()");

        return false;
    }

    error_wsa();
    error(L"socket_disconnect() - Ошибка при вызове Windows::shutdown() - unknown code");

    return false;
}





bool
socket_send(socket_handle socket, const byte * data, const uint32 length) {
    socket = socket_swap_handle(socket);

    // Отправлять нечего, считаем, что отправка совершена
    if(length == 0)
    {
        return true;
    }

    if(length > 0x7FFFFFFF)
    {
        error_uint64("socket_send() - length слишком велико. length = ", length);
        return false;
    }




    // Windows::send() может отправить лишь часть данных, поэтому отправляем всю порцию в цикле до конца данных
    uint32 Смещение = 0;

    while(true){
        // Осталось байт для отправки
        uint32 Осталось = length - Смещение;

        int Результат = Windows::send(
            socket,
            (char *)(data + Смещение),
            Осталось,
            0
        );

        if(Результат == SOCKET_ERROR)
        {
            error_wsa();
            error("socket_send() - ошибка в Windows::send()");
            return false;
        }

        if (Результат < 0)
        {
            error_wsa();
            error_uint64("socket_send() - ошибка в Windows::send(): Результат < 0. Результат = ", Результат);
            return false;
        }

        // Отправлено 0 байт? Это может быть бесконечный цикл.
        if (Результат == 0)
        {
            error_wsa();
            error("socket_send() - ошибка в Windows::send(): Результат == 0.");
            return false;
        }

        // Отправлено больше, чем просили?
        if ((uint32)Результат > Осталось)
        {
            error_wsa();
            error("socket_send() - ошибка в Windows::send(): Отправлено больше, чем просили.");
            return false;
        }




        Смещение += Результат;

        if(Смещение >= length)
        {
            break;
        }
    }

    return true;
}




bool
socket_receive(socket_handle socket, byte * buffer, uint32 * length) {
    socket = socket_swap_handle(socket);

    if (buffer == null)
    {
        error("socket_receive() - buffer == null");
        return false;
    }

    if (length == null)
    {
        error("socket_receive() - length == null");
        return false;
    }

    if (*length == 0)
    {
        error("socket_receive() - *length == 0");
        return false;
    }

    if (*length > 0x7FFFFFFF)
    {
        error_uint64("socket_receive() - *length слишком велико. *length = ", *length);
        return false;
    }




    int Результат = Windows::recv(
        socket,
        (char *)buffer,
        *length,
        0
    );

    // If the connection has been gracefully closed, the return value is zero.
    if(Результат == 0)
    {
        return false;
    }

    if (Результат == SOCKET_ERROR)
    {
        error_wsa();
        error("socket_receive() - ошибка в Windows::recv()");
        return false;
    }

    if (Результат < 0)
    {
        error_wsa();
        error_uint64("socket_receive() - ошибка в Windows::recv(): Результат < 0. Результат = ", Результат);
        return false;
    }




    *length = Результат;

    return true;
}




proc
socket_get_local_address_and_port(socket_handle socket, uint32 * Адрес, uint16 * Порт)
{
    struct Windows::sockaddr_in Sockaddr_In;
    int Длина = sizeof(Sockaddr_In);

    int Результат = Windows::getsockname(
        socket,
        (struct Windows::sockaddr *)&Sockaddr_In,
        &Длина
    );

    // If no error occurs, getsockname returns zero
    if (Результат == 0)
    {
        if (Sockaddr_In.sin_family != AF_INET)
        {
            throw "socket_get_local_address_and_port() - Реализовано только для IPv4";
        }

        *Адрес = Sockaddr_In.sin_addr.S_un.S_addr;
        *Порт = Sockaddr_In.sin_port;

        return;
    }
    //Otherwise, a value of SOCKET_ERROR is returned,
    // and a specific error code can be retrieved by calling WSAGetLastError
    else if (Результат == SOCKET_ERROR)
    {
        error_wsa();
        throw "socket_get_local_address_and_port() - SOCKET_ERROR";
    }
    else
    {
        throw "socket_get_local_address_and_port() - неизвестный результат";
    }
}




proc
socket_get_remote_address_and_port(socket_handle socket, uint32 * Адрес, uint16 * Порт)
{
    struct Windows::sockaddr_in Sockaddr_In;
    int Длина = sizeof(Sockaddr_In);

    int Результат = Windows::getpeername(
        socket,
        (struct Windows::sockaddr *)&Sockaddr_In,
        &Длина
    );

    // If no error occurs, getsockname returns zero
    if (Результат == 0)
    {
        if (Sockaddr_In.sin_family != AF_INET)
        {
            throw "socket_get_remote_address_and_port() - Реализовано только для IPv4";
        }

        *Адрес = Sockaddr_In.sin_addr.S_un.S_addr;
        *Порт = Sockaddr_In.sin_port;

        return;
    }
    //Otherwise, a value of SOCKET_ERROR is returned,
    // and a specific error code can be retrieved by calling WSAGetLastError
    else if (Результат == SOCKET_ERROR)
    {
        error_wsa();
        throw "socket_get_remote_address_and_port() - SOCKET_ERROR";
    }
    else
    {
        throw "socket_get_remote_address_and_port() - неизвестный результат";
    }
}




bool
socket_send_to(socket_handle socket, const uint32 address, const uint16 port, const byte * datagram, const uint32 length){
	socket = socket_swap_handle(socket);

	struct Windows::sockaddr_in to;
	to.sin_family = AF_INET;
	to.sin_addr.S_un.S_addr = address;
	to.sin_port = port;
	*(uint64 *)to.sin_zero = 0;

	int result = Windows::sendto(socket, (const char *)datagram, length, 0, (struct Windows::sockaddr *)&to, sizeof(to));
	if(result == length) return true;

	if(result == SOCKET_ERROR){
		error_wsa();
		error("socket_send_to() - error in Windows::sendto()");
		return false;
	}

	error_uint64("socket_send_to() - Windows::sendto() - bytes sent and requested are different. sent = ", result);
	error_uint64("socket_send_to() - requested = ", length);
	return false;
}





bool
socket_receive_from(socket_handle socket, uint32 * address, uint16 * port, byte * datagram, uint32 * length){
	socket = socket_swap_handle(socket);

	struct Windows::sockaddr_in from;
	int from_length = sizeof(from);

	int result = Windows::recvfrom(socket, (char *)datagram, *length, 0, (struct Windows::sockaddr *)&from, &from_length);

	if(result == SOCKET_ERROR){
		int last_error = Windows::WSAGetLastError();

		/* Usual errors - don't report */

		/* Message was too large for buffer and was truncated */
		if(last_error == WSAEMSGSIZE) return false;
		/* Blocking operation was interrupted */
		if(last_error == WSAEINTR) return false;
		/* The network subsystem has failed */
		//if(last_error == WSAENETDOWN) return false;
		/* The socket has been shut down */
		//if(last_error == WSAESHUTDOWN) return false;
		/* Connection was forcibly closed by the remote host */
		//if(last_error == WSAECONNRESET) return false;

		error_wsa();
		error("socket_receive_from() - error in Windows::recvfrom()");
		return false;
	}

	/* Only IPv4 must arrive */

	if(from_length != sizeof(from)){
		error_uint64("socket_receive_from() - strange: packet with different \"from_length\" came. from_length = ", from_length);
		return false;
	}

	if(from.sin_family != AF_INET){
		error_uint64("socket_receive_from() - strange: packet with different address family came. sin_family = ", from.sin_family);
		return false;
	}

	*length = result;
	*address = from.sin_addr.S_un.S_addr;
	*port = from.sin_port;
	return true;
}





bool
string_to_address(const char * string, uint32 * address){
	const uint buffer_length = 5;
	char buffer[buffer_length];

	for(uint index = 0; index < 4; index++){
		const char * dot_end;
		if(index == 3) dot_end = strchr(string, 0);
		else dot_end = strchr(string, '.');

		if(!dot_end) return false;

		uint length = dot_end - string;
		if(length == 0 || length > 3) return false;

		for(uint i = 0; i < length; i++){
			char character = string[i];
			if(!isdigit(character)) return false;
			buffer[i] = character;
		}
		buffer[length] = 0;

		int number = atoi(buffer);
		if(number > 255) return false;

		*((uint8 *)address + index) = (uint8)number;

		string = dot_end + 1;
	}

	return true;
}





bool
address_to_string(const uint32 address, char * string, const uint string_buffer_length){
	if(string_buffer_length == 0) return false;

	string[0] = 0;

	const uint buffer_length = 20;
	char buffer[buffer_length];

	for(uint index = 0; index < 4; index++){
		uint8 current = *((uint8 *)&address + index);
		_itoa(current, buffer, 10);
		buffer[buffer_length - 1] = 0;

		if(!char_append(string, string_buffer_length, buffer)){
			error("address_to_string(char *) - error in char_append() - 1");
			return false;
		}

		if(index != 3){
			if(!char_append(string, string_buffer_length, ".")){
				error("address_to_string(char *) - error in char_append() - 2");
				return false;
			}
		}
	}

	return true;
}





bool
string_to_port(const char * string, uint16 * port){
	uint string_length = strlen(string);

	if(string_length == 0 || string_length > 5) return false;
	for(uint i = 0; i < string_length; i++) if(!isdigit(string[i])) return false;

	int number = atoi(string);
	if(number > 65535) return false;

	*port = swap16((uint16)number);
	return true;
}





bool
port_to_string(const uint16 port, char * string, const uint string_buffer_length){
	if(string_buffer_length < 6){
		error_uint64("port_to_string(char *) - string_buffer_length can be not enough for conversion. string_buffer_length = ", string_buffer_length);
		return false;
	}

	_itoa(swap16(port), string, 10);
	string[string_buffer_length - 1] = 0;

	return true;
}





bool
string_to_address(const wchar_t * string, uint32 * address){
	const uint buffer_length = 5;
	wchar_t buffer[buffer_length];

	for(uint index = 0; index < 4; index++){
		const wchar_t * dot_end;
		if(index == 3) dot_end = wcschr(string, 0);
		else dot_end = wcschr(string, L'.');

		if(!dot_end) return false;

		uint length = dot_end - string;
		if(length == 0 || length > 3) return false;

		for(uint i = 0; i < length; i++){
			wchar_t character = string[i];
			if(!iswdigit(character)) return false;
			buffer[i] = character;
		}
		buffer[length] = 0;

		int number = _wtoi(buffer);
		if(number > 255) return false;

		*((uint8 *)address + index) = (uint8)number;

		string = dot_end + 1;
	}

	return true;
}





bool
address_to_string(const uint32 address, wchar_t * string, const uint string_buffer_length){
	if(string_buffer_length == 0) return false;

	string[0] = 0;

	const uint buffer_length = 20;
	wchar_t buffer[buffer_length];

	for(uint index = 0; index < 4; index++){
		uint8 current = *((uint8 *)&address + index);
		_itow(current, buffer, 10);
		buffer[buffer_length - 1] = 0;

		if(!wchar_t_append(string, string_buffer_length, buffer)){
			error("address_to_string(wchar_t *) - error in wchar_t_append() - 1");
			return false;
		}

		if(index != 3){
			if(!wchar_t_append(string, string_buffer_length, L".")){
				error("address_to_string(wchar_t *) - error in wchar_t_append() - 2");
				return false;
			}
		}
	}

	return true;
}





bool
string_to_port(const wchar_t * string, uint16 * port){
	uint string_length = wcslen(string);

	if(string_length == 0 || string_length > 5) return false;
	for(uint i = 0; i < string_length; i++) if(!iswdigit(string[i])) return false;

	int number = _wtoi(string);
	if(number > 65535) return false;

	*port = swap16((uint16)number);
	return true;
}





bool
port_to_string(const uint16 port, wchar_t * string, const uint string_buffer_length){
	if(string_buffer_length < 6){
		error_uint64("port_to_string(wchar_t *) - string_buffer_length can be not enough for conversion. string_buffer_length = ", string_buffer_length);
		return false;
	}

	_itow(swap16(port), string, 10);
	string[string_buffer_length - 1] = 0;

	return true;
}
