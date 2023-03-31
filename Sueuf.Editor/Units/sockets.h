#pragma once

#include "generic.h"

/*	winsock2.h: typedef UINT_PTR SOCKET;

	BaseTsd.h:

	if defined(_WIN64)
		typedef unsigned __int64 UINT_PTR;
	else
		typedef unsigned int UINT_PTR;
	endif
*/
#if defined(_WIN64)
	typedef unsigned __int64 socket_handle;
#else
	typedef unsigned int socket_handle;
#endif

enum address_family {
	/* ws2def.h: #define AF_INET 2 */
	ipv4 = 2,
	/* ws2def.h: #define AF_INET6 23 */
	ipv6 = 23
};

enum socket_type {
	/* WinSock2.h: #define SOCK_STREAM 1 */
	stream = 1,
	/* WinSock2.h: #define SOCK_DGRAM 2 */
	datagram = 2
};

enum socket_protocol {
	/* ws2def.h: enum IPPROTO::IPPROTO_TCP = 6 */
	tcp = 6,
	/* ws2def.h: enum IPPROTO::IPPROTO_UDP = 17 */
	udp = 17
};

bool sockets_initialize();
bool sockets_release();

socket_handle socket_create(const address_family family, const socket_type type, const socket_protocol protocol);
bool socket_close(socket_handle socket);

/* Address and port - network byte order, everywhere */

/* Following functions are for IPv4 only */

// address и port должны передаваться в сетевом порядке
bool socket_bind(socket_handle socket, const uint32 address, const uint16 port);

bool socket_listen(socket_handle socket, const uint32 back_log);

// Возвращает описатель сокета или null в случае ошибки
socket_handle socket_accept(socket_handle socket);

bool socket_disconnect(socket_handle socket);

// TCP send
bool socket_send(socket_handle socket, const byte * data, const uint32 length);

// TCP receive
// length - на входе длина буфера, на выходе - количество полученных байт
bool socket_receive(socket_handle socket, byte * buffer, uint32 * length);

// Получает локальный адрес и порт
// Только IPv4
proc socket_get_local_address_and_port(socket_handle socket, uint32 * Адрес, uint16 * Порт);

// Получает удалённый адрес и порт соединённого сокета
// Только IPv4
proc socket_get_remote_address_and_port(socket_handle socket, uint32 * Адрес, uint16 * Порт);

bool socket_send_to(socket_handle socket, const uint32 address, const uint16 port, const byte * datagram, const uint32 length);
bool socket_receive_from(socket_handle socket, uint32 * address, uint16 * port, byte * datagram, uint32 * length);

bool string_to_address(const char * string, uint32 * address);
bool address_to_string(const uint32 address, char * string, const uint string_buffer_length);
bool string_to_port(const char * string, uint16 * port);
bool port_to_string(const uint16 port, char * string, const uint string_buffer_length);

bool string_to_address(const wchar_t * string, uint32 * address);
bool address_to_string(const uint32 address, wchar_t * string, const uint string_buffer_length);
bool string_to_port(const wchar_t * string, uint16 * port);
bool port_to_string(const uint16 port, wchar_t * string, const uint string_buffer_length);
