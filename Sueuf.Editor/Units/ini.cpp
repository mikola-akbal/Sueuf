#define _CRT_SECURE_NO_WARNINGS
#include <string.h>
#include <stdlib.h>

#include "generic.h"
#include "files.h"
#include "memory.h"
#include "errors.h"
#include "sockets.h"
#include "Sueuf.h"




bool
ini_read(const wchar_t * path, const byte * section, const byte * key, byte * value, const uint value_buffer_length)
{
	if(value_buffer_length == 0) { error("ini_read(byte *) - incorrect parameter: (value_buffer_length == 0)"); return false; }

	bool result = false;

	file_handle file = null;
	byte * ini = null;

	do {
		bool exist;
		if(!does_file_exist(path, &exist)){
			error("ini_read(byte *) - error in does_file_exist()");
			break;
		}

		/* Absence of ini file is typical situation - don't report */
		if(!exist) break;

		file = file_open(path, access_read, share_read);
		if(!file){
			error(L"ini_read(byte *) - error in file_open(). path = \"", path, L"\"");
			break;
		}

		uint64 length64;
		if(!file_get_length(file, &length64)) { error("ini_read(file) - error in file_get_length()"); break; }
		uint32 length = (uint32)length64;

		ini = (byte *)memory_allocate(length + sizeof(byte) * 2); /* Additional space for null-termination characters */
		if(!ini) { error("ini_read(byte *) - error in memory_allocate()"); break; }

		if(!file_set_position(file, file_begin, 0)) { error("ini_read(file) - error in file_set_position()"); break; }

		uint32 bytes_read;
		if(!file_read(file, (byte *)ini, length, &bytes_read)) { error("ini_read(file) - error in file_read()"); break; }

		if(bytes_read != length) { error("ini_read(byte *) - bytes_read != length"); break; }

		/*	Null-termination characters after file text.
			Two - for secure text ending: single zero byte can be last byte of multibyte sequence.
		*/
		*((byte *)ini + length + 0) = 0;
		*((byte *)ini + length + 1) = 0;

		const uint64 buffer_length = 256;
		byte buffer[buffer_length];
		buffer[0] = 0;

		if(!Sueuf_Append(buffer, buffer_length, (byte *)"[")) { error("ini_read(byte *) - error in Sueuf_Append() - 1"); break; }
		if(!Sueuf_Append(buffer, buffer_length, section)) { error("ini_read(byte *) - error in Sueuf_Append() - 2"); break; }
		if(!Sueuf_Append(buffer, buffer_length, (byte *)"]")) { error("ini_read(byte *) - error in Sueuf_Append() - 3"); break; }

		byte * section_begin = Sueuf_Search(ini, buffer);
		if(!section_begin) break;

		byte * section_body = section_begin + Sueuf_Length_In_Bytes(buffer);

		byte * section_end = Sueuf_Search(section_body, (byte *)"[");
		if(section_end) *section_end = 0;

		buffer[0] = 0;
		if(!Sueuf_Append(buffer, buffer_length, (byte *)"\r\n")) { error("ini_read(byte *) - error in Sueuf_Append() - 4"); break; }
		if(!Sueuf_Append(buffer, buffer_length, key)) { error("ini_read(byte *) - error in Sueuf_Append() - 5"); break; }
		if(!Sueuf_Append(buffer, buffer_length, (byte *)"=")) { error("ini_read(byte *) - error in Sueuf_Append() - 6"); break; }

		byte * key_begin = Sueuf_Search(section_body, buffer);
		if(!key_begin) break;

		byte * value_begin = key_begin + Sueuf_Length_In_Bytes(buffer);

		byte * value_end = Sueuf_Search(value_begin, (byte *)"\r\n");
		if(value_end) *value_end = 0;

		value[0] = 0;
		if(!Sueuf_Append(value, value_buffer_length, value_begin)) { error("ini_read(byte *) - error in Sueuf_Append() - 7"); break; }

		result = true;
	} while(null);

	file_close(file);
	memory_free(ini);

	return result;
}




bool
ini_read(const wchar_t * path, const byte * section, const byte * key, wchar_t * value, const uint value_buffer_length)
{
	bool result = false;

	byte * buffer = null;

	do {
		bool exist;
		if(!does_file_exist(path, &exist)){
			error("ini_read(wchar_t *) - error in does_file_exist()");
			break;
		}

		/* Absence of ini file is typical situation - don't report */
		if(!exist) break;

		uint buffer_length = value_buffer_length * 3; /* UTF-16LE needs maximum 3 bytes in byte */

		buffer = (byte *)memory_allocate(buffer_length);
		if(!buffer){
			error_uint64("ini_read(wchar_t *) - error in memory_allocate(). buffer_length = ", buffer_length);
			break;
		}

		if(!ini_read(path, section, key, buffer, buffer_length)){
			/* Absence of value in ini file is typical situation - don't report */
			break;
		}

		if(!Convert_Sueuf_To_Utf_16_Le(buffer, value, value_buffer_length)){
			error("ini_read(wchar_t *) - error in Convert_Sueuf_To_Utf_16_Le()");
			break;
		}

		result = true;
	} while(null);

	memory_free(buffer);

	return result;
}




bool
ini_write(const wchar_t * path, const byte * section, const byte * key, const byte * value)
{
	bool result = false;

	file_handle file = null;
	byte * original = null;
	byte * modified = null;

	do {
		file = file_open(path, access_read_write, share_none);
		if(!file){
			error(L"ini_write(byte *) - error in file_open(). path = \"", path, L"\"");
			break;
		}

		uint64 original_length64;
		if(!file_get_length(file, &original_length64)) { error("ini_write(byte *) - error in file_get_length()"); break; }

		uint32 original_length = (uint32)original_length64;

		original = (byte *)memory_allocate(original_length + sizeof(byte) * 2); /* Additional space for null-termination characters */
		if(!original) { error("ini_write(byte *) - error in memory_allocate(original)"); break; }

		uint32 bytes_read;
		if(!file_read(file, (byte *)original, original_length, &bytes_read)) { error("ini_write(byte *) - error in file_read()"); break; }

		if(bytes_read != original_length) { error("ini_write(byte *) - bytes_read != original_length"); break; }

		/* Null-termination caracters after ini text */
		original[original_length + 0] = 0;
		original[original_length + 1] = 0;

		uint section_length = Sueuf_Length_In_Bytes(section) + 2 * sizeof(byte); /* [section] */
		uint key_length = Sueuf_Length_In_Bytes(key) + sizeof(byte); /* key= */
		uint value_length = Sueuf_Length_In_Bytes(value);
		uint modified_length = original_length
									+ 2 * sizeof(byte) /* \r\n */
									+ section_length
									+ 2 * sizeof(byte) /* \r\n */
									+ key_length
									+ value_length
									+ 2 * sizeof(byte) /* \r\n */
									+ 1 * sizeof(byte) /* null termination */
									+ 20 * sizeof(byte); /* to be sure that space is sufficient */

		modified = (byte *)memory_allocate(modified_length);
		if(!modified) { error("ini_write(byte *) - error in memory_allocate(modified)"); break; }

		const uint buffer_length = 256;
		byte buffer[buffer_length];
		buffer[0] = 0;

		if(!Sueuf_Append(buffer, buffer_length, (byte *)"[")) { error("ini_write(byte *) - error in Sueuf_Append() - 01"); break; }
		if(!Sueuf_Append(buffer, buffer_length, section)) { error("ini_write(byte *) - error in Sueuf_Append() - 02"); break; }
		if(!Sueuf_Append(buffer, buffer_length, (byte *)"]")) { error("ini_write(byte *) - error in Sueuf_Append() - 03"); break; }

		byte * section_begin = Sueuf_Search(original, buffer); /* [section] */
		if(!section_begin){
			modified[0] = 0;
			/* copy entire original ini to modified */
			if(!Sueuf_Append(modified, modified_length, original)) { error("ini_write(byte *) - error in Sueuf_Append() - 04"); break; }
			/* new line */
			if(Sueuf_Length_In_Bytes(original)) if(!Sueuf_Append(modified, modified_length, (byte *)"\r\n")) { error("ini_write(byte *) - error in Sueuf_Append() - 05"); break; }
			/* [section] */
			if(!Sueuf_Append(modified, modified_length, buffer)) { error("ini_write(byte *) - error in Sueuf_Append() - 06"); break; }
			/* new line */
			if(!Sueuf_Append(modified, modified_length, (byte *)"\r\n")) { error("ini_write(byte *) - error in Sueuf_Append() - 07"); break; }
			/* key */
			if(!Sueuf_Append(modified, modified_length, key)) { error("ini_write(byte *) - error in Sueuf_Append() - 08"); break; }
			/* = */
			if(!Sueuf_Append(modified, modified_length, (byte *)"=")) { error("ini_write(byte *) - error in Sueuf_Append() - 09"); break; }
			/* value */
			if(!Sueuf_Append(modified, modified_length, value)) { error("ini_write(byte *) - error in Sueuf_Append() - 10"); break; }
			/* new line */
			if(!Sueuf_Append(modified, modified_length, (byte *)"\r\n")) { error("ini_write(byte *) - error in Sueuf_Append() - 11"); break; }

			if(!file_set_length(file, 0)) { error("ini_write(byte *) - error in file_set_length() - 1"); break; }
			if(!file_set_position(file, file_begin, 0)) { error("ini_write(byte *) - error in file_set_position() - 1"); break; }
			if(!file_write(file, (byte *)modified, (uint32)Sueuf_Length_In_Bytes(modified))) { error("ini_write(byte *) - error in file_write() - 1"); break; }

			result = true;
			break;
		}

		byte * section_body = section_begin + Sueuf_Length_In_Bytes(buffer);
		byte * section_end = Sueuf_Search(section_body, (byte *)"[");

		buffer[0] = 0;
		if(!Sueuf_Append(buffer, buffer_length, (byte *)"\r\n")) { error("ini_write(byte *) - error in Sueuf_Append() - 12"); break; }
		if(!Sueuf_Append(buffer, buffer_length, key)) { error("ini_write(byte *) - error in Sueuf_Append() - 13"); break; }
		if(!Sueuf_Append(buffer, buffer_length, (byte *)"=")) { error("ini_write(byte *) - error in Sueuf_Append() - 14"); break; }

		byte * key_begin = Sueuf_Search(section_body, buffer);
		if(!key_begin || (section_end && key_begin && key_begin > section_end)){
			/* memcpy original until section body */
			uint64 original_length_until_section_body = section_body - original;
			memcpy(modified, original, (uint)original_length_until_section_body);
			modified[original_length_until_section_body] = 0;
			/* \r\nkey= */
			if(!Sueuf_Append(modified, modified_length, buffer)) { error("ini_write(byte *) - error in Sueuf_Append() - 15"); break; }
			/* value */
			if(!Sueuf_Append(modified, modified_length, value)) { error("ini_write(byte *) - error in Sueuf_Append() - 16"); break; }
			/* new line */
			if(*section_body != '\r') if(!Sueuf_Append(modified, modified_length, (byte *)"\r\n")) { error("ini_write(byte *) - error in Sueuf_Append() - 17"); break; }
			/* residue of original ini - beginning from section_body */
			if(!Sueuf_Append(modified, modified_length, section_body)) { error("ini_write(byte *) - error in Sueuf_Append() - 18"); break; }

			if(!file_set_length(file, 0)) { error("ini_write(byte *) - error in file_set_length() - 2"); break; }
			if(!file_set_position(file, file_begin, 0)) { error("ini_write(byte *) - error in file_set_position() - 2"); break; }
			if(!file_write(file, (byte *)modified, (uint32)Sueuf_Length_In_Bytes(modified))) { error("ini_write(byte *) - error in file_write() - 2"); break; }

			result = true;
			break;
		}

		byte * value_body = key_begin + Sueuf_Length_In_Bytes(buffer);
		byte * value_end = Sueuf_Search(value_body, (byte *)"\r\n");

		/* memcpy original until value body */
		uint64 original_length_until_value_body = value_body - original;
		memcpy(modified, original, (uint)original_length_until_value_body);
		modified[original_length_until_value_body] = 0;
		/* value */
		if(!Sueuf_Append(modified, modified_length, value)) { error("ini_write(byte *) - error in Sueuf_Append() - 19"); break; }

		if(value_end){
			/* residue of original ini - beginning from value_end */
			if(!Sueuf_Append(modified, modified_length, value_end)) { error("ini_write(byte *) - error in Sueuf_Append() - 20"); break; }
		}
		else{
			/* new line */
			if(!Sueuf_Append(modified, modified_length, (byte *)"\r\n")) { error("ini_write(byte *) - error in Sueuf_Append() - 21"); break; }
		}

		if(!file_set_length(file, 0)) { error("ini_write(byte *) - error in file_set_length() - 3"); break; }
		if(!file_set_position(file, file_begin, 0)) { error("ini_write(byte *) - error in file_set_position() - 3"); break; }
		if(!file_write(file, (byte *)modified, (uint32)Sueuf_Length_In_Bytes(modified))) { error("ini_write(byte *) - error in file_write() - 3"); break; }

		result = true;
	} while(null);

	file_close(file);
	memory_free(original);
	memory_free(modified);

	return result;
}




bool
ini_write(const wchar_t * path, const byte * section, const byte * key, const wchar_t * value)
{
	bool result = false;

	byte * buffer = null;

	do {
		uint value_length = wcslen(value);
		uint buffer_length = value_length * 3; /* UTF-16LE needs maximum 3 bytes in byte */

		buffer = (byte *)memory_allocate(buffer_length);
		if(!buffer){
			error_uint64("ini_write(wchar_t *) - error in memory_allocate(). buffer_length = ", buffer_length);
			break;
		}

		if(!Convert_Utf_16_Le_To_Sueuf(value, buffer, buffer_length)){
			error("ini_write(wchar_t *) - error in Convert_Utf_16_Le_To_Sueuf()");
			break;
		}

		if(!ini_write(path, section, key, buffer)){
			error("ini_write(wchar_t *) - error in ini_write(wchar_t *, byte *)");
			break;
		}

		result = true;
	} while(null);

	memory_free(buffer);

	return result;
}




bool
ini_read_uint32(const wchar_t * path, const byte * section, const byte * key, uint32 * value)
{
	bool exist;
	if(!does_file_exist(path, &exist)){
		error("ini_read_uint32() - error in does_file_exist()");
		return false;
	}

	/* Absence of ini file is typical situation - don't report */
	if(!exist) return false;

	const uint32 buffer_length = 40;
	byte buffer[buffer_length];

	if(!ini_read(path, section, key, (byte *)buffer, buffer_length)){
		/* Absence of value in ini file is typical situation - don't report */
		return false;
	}

	*value = (uint32)atoi((char *)buffer);

	return true;
}




bool
ini_write_uint32(const wchar_t * path, const byte * section, const byte * key, const uint32 value)
{
	const uint32 buffer_length = 40;
	char buffer[buffer_length];

	_itoa(value, buffer, 10);

	buffer[buffer_length - 1] = 0;
	Normalize_Char_To_Sueuf(buffer);

	if(!ini_write(path, section, key, (byte *)buffer)){
		error("ini_write_uint32() - error in ini_write(byte *)");
		return false;
	}

	return true;
}




bool
ini_read_ipv4(const wchar_t * path, const byte * section, const byte * key, uint32 * address)
{
	bool exist;
	if(!does_file_exist(path, &exist)){
		error("ini_read_ipv4() - error in does_file_exist()");
		return false;
	}

	/* Absence of ini file is typical situation - don't report */
	if(!exist) return false;

	const uint32 buffer_length = 40;
	byte buffer[buffer_length];

	if(!ini_read(path, section, key, (byte *)buffer, buffer_length)){
		/* Absence of value in ini file is typical situation - don't report */
		return false;
	}

	if(!string_to_address((char *)buffer, address)){
		error("ini_read_ipv4() - error in string_to_address()");
		return false;
	}

	return true;
}
