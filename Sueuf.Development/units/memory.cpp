#include <string.h>
#include <stdlib.h>

#include "generic.h"
#include "errors.h"




byte *
memory_allocate_levelling(const uint length, const uint levelling, bool executing_of_error)
{
	if(length == 0)
	{
		if (executing_of_error == false)
		{
			error("memory_allocate_levelling() - length can not be 0");
		}

		return null;
	}




	if (!(levelling ==   1 ||
		  levelling ==   2 ||
	      levelling ==   4 ||
	      levelling ==   8 ||
	      levelling ==  16 ||
	      levelling ==  32 ||
	      levelling ==  64 ||
	      levelling == 128))
	{
		if (executing_of_error == false)
		{
			error("memory_allocate_levelling() - levelling is not one of {1,2,4,8,16,32,64,128}");
		}

		return null;
	}




	uint header_length;
	if(levelling <= 16) header_length = 16;
	else header_length = levelling;

	if(length > (uint)(sint)0xFFFFFFFF - header_length)
	{
		if (executing_of_error == false)
		{
			error("memory_allocate_levelling() - length > (uint)(sint)0xFFFFFFFF - header_length");
		}

		return null;
	}




	uint common_length = header_length + length;

	byte * common = (byte *)_aligned_malloc(common_length, levelling);

	if(!common)
	{
		if (executing_of_error == false)
		{
			error_errno();

			error_uint64("memory_allocate_levelling() - error in _aligned_malloc(). common_length = ", common_length);
		}

		return null;
	}




	byte * result = common + header_length;

	*((uint *)result - 1) = levelling;
	*((uint *)result - 2) = common_length;

	return result;
}




byte *
memory_allocate(const uint length, bool executing_of_error)
{
	byte * result = memory_allocate_levelling(length, 1, executing_of_error);

	if (!result)
	{
		if (executing_of_error == false)
		{
			error("memory_allocate() - error in memory_allocate_levelling()");
		}

		return null;
	}

	return result;
}




proc
memory_free(generic * address, const bool erase, bool executing_of_error)
{
	if (address == null)
	{
		return;
	}




	uint levelling = *((uint *)address - 1);




	uint header_length;

	if (levelling <= 16)
	{
		header_length = 16;
	}
	else
	{
		header_length = levelling;
	}




	byte * origin = (byte *)address - header_length;




	if (erase == true)
	{
		uint common_length = *((uint *)address - 2);

		memset(origin, 0, common_length);
	}




	_aligned_free(origin);
}
