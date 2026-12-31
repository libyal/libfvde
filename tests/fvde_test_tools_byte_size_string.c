/*
 * Tools byte size string functions test program
 *
 * Copyright (C) 2011-2026, Joachim Metz <joachim.metz@gmail.com>
 *
 * Refer to AUTHORS for acknowledgements.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#include <common.h>
#include <file_stream.h>
#include <system_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fvde_test_libcerror.h"
#include "fvde_test_macros.h"
#include "fvde_test_unused.h"

#include "../fvdetools/byte_size_string.h"

uint64_t fvde_test_tools_byte_size_string_test_sizes[ 9 ] = {
	0ULL,
	512ULL,
	1536ULL,
	1048576ULL,
	1073741824ULL,
	1099511627776ULL,
	1125899906842624ULL,
	1152921504606846976ULL,
	(uint64_t) 1024ULL * 1023ULL
};

const system_character_t *fvde_test_tools_byte_size_string_test_strings[ 13 ] = {
	_SYSTEM_STRING( "512 B" ),
	_SYSTEM_STRING( "1.5 KiB" ),
	_SYSTEM_STRING( "2.250 MiB" ),
	_SYSTEM_STRING( "4 GiB" ),
	_SYSTEM_STRING( "1 TiB" ),
	_SYSTEM_STRING( "1 PiB" ),
	_SYSTEM_STRING( "1 EiB" ),
	_SYSTEM_STRING( "1 ZiB" ),
	_SYSTEM_STRING( "1 YiB" ),
	_SYSTEM_STRING( "10 KB" ),
	_SYSTEM_STRING( "10 MB" ),
	_SYSTEM_STRING( "256" ),
	_SYSTEM_STRING( "4k" )
};

/* Tests the byte_size_string_create and byte_size_string_create_with_decimal_point functions
 * Returns 1 if successful or 0 if not
 */
int fvde_test_tools_byte_size_string_create(
     void )
{
	system_character_t byte_size_string[ 32 ];

	libcerror_error_t *error = NULL;
	int result               = 0;
	int size_index           = 0;

	/* Test regular cases with MEBIBYTE and MEGABYTE units
	 */
	for( size_index = 0;
	     size_index < 9;
	     size_index++ )
	{
		result = byte_size_string_create(
		          byte_size_string,
		          32,
		          fvde_test_tools_byte_size_string_test_sizes[ size_index ],
		          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
		          &error );

		FVDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FVDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = byte_size_string_create_with_decimal_point(
		          byte_size_string,
		          32,
		          fvde_test_tools_byte_size_string_test_sizes[ size_index ],
		          BYTE_SIZE_STRING_UNIT_MEGABYTE,
		          '.',
		          &error );

		FVDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FVDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test clamping remainder > 9 (e.g., 1023 bytes over 1024 -> 999 -> remainder = 10 -> 9)
	 */
	result = byte_size_string_create_with_decimal_point(
	          byte_size_string,
	          32,
	          2047ULL,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
	          '.',
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = byte_size_string_create(
	          NULL,
	          32,
	          1024,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = byte_size_string_create_with_decimal_point(
	          NULL,
	          32,
	          1024,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
	          '.',
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = byte_size_string_create_with_decimal_point(
	          byte_size_string,
	          8,
	          1024,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
	          '.',
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the byte_size_string_convert and byte_size_string_convert_with_decimal_point functions
 * Returns 1 if successful or 0 if not
 */
int fvde_test_tools_byte_size_string_convert(
     void )
{
	libcerror_error_t *error = NULL;
	size_t string_length     = 0;
	uint64_t size            = 0;
	int result               = 0;
	int string_index         = 0;

	/* Test regular cases
	 */
	for( string_index = 0;
	     string_index < 13;
	     string_index++ )
	{
		string_length = system_string_length(
		                 fvde_test_tools_byte_size_string_test_strings[ string_index ] );

		result = byte_size_string_convert(
		          fvde_test_tools_byte_size_string_test_strings[ string_index ],
		          string_length,
		          &size,
		          &error );

		FVDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FVDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	result = byte_size_string_convert_with_decimal_point(
	          _SYSTEM_STRING( "1,5 KiB" ),
	          7,
	          ',',
	          &size,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 size,
	 (uint64_t) 1524 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = byte_size_string_convert(
	          NULL,
	          4,
	          &size,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = byte_size_string_convert(
	          _SYSTEM_STRING( "1024" ),
	          4,
	          NULL,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = byte_size_string_convert_with_decimal_point(
	          _SYSTEM_STRING( "10 X" ),
	          4,
	          '.',
	          &size,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc FVDE_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] FVDE_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc FVDE_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] FVDE_TEST_ATTRIBUTE_UNUSED )
#endif
{
	FVDE_TEST_UNREFERENCED_PARAMETER( argc )
	FVDE_TEST_UNREFERENCED_PARAMETER( argv )

	FVDE_TEST_RUN(
	 "byte_size_string_create",
	 fvde_test_tools_byte_size_string_create );

	FVDE_TEST_RUN(
	 "byte_size_string_convert",
	 fvde_test_tools_byte_size_string_convert );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
