#include <stdlib.h>

#include "generic.h"
#include "errors.h"

static
proc
invalid_parameter_handler(const wchar_t * expression, const wchar_t * function, const wchar_t * file, unsigned int line, uintptr_t reserved){
	error("****************** CRT invalid parameter handler ******************");
	if(expression) error(L"expression = \"", expression, L"\"");
	if(function) error(L"function = \"", function, L"\"");
	if(file) error(L"file = \"", file, L"\"");
	if(line) error_uint64("line = ", line);
	if(reserved) error_uint64("reserved = ", reserved);
	error("*************** CRT invalid parameter handler - end ***************");
}

proc
crt_initialize(){
	_set_invalid_parameter_handler(invalid_parameter_handler);
}
