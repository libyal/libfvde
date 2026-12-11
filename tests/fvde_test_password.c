/*
 * Library password functions test program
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
#include <memory.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fvde_test_libcerror.h"
#include "fvde_test_libfvde.h"
#include "fvde_test_macros.h"
#include "fvde_test_memory.h"
#include "fvde_test_unused.h"

#include "../libfvde/libfvde_password.h"

#if defined( __GNUC__ ) && !defined( LIBFVDE_DLL_IMPORT )

/* Tests the libfvde_password_pbkdf2 function
 * Returns 1 if successful or 0 if not
 */
int fvde_test_password_pbkdf2(
     void )
{
	uint8_t expected_data_iter1[ 32 ] = {
		0x12, 0x0f, 0xb6, 0xcf, 0xfc, 0xf8, 0xb3, 0x2c, 0x43, 0xe7, 0x22, 0x52, 0x56, 0xc4, 0xf8, 0x37,
		0xa8, 0x65, 0x48, 0xc9, 0x2c, 0xcc, 0x35, 0x48, 0x08, 0x05, 0x98, 0x7c, 0xb7, 0x0b, 0xe1, 0x7b };

	uint8_t expected_data_iter2[ 40 ] = {
		0xae, 0x4d, 0x0c, 0x95, 0xaf, 0x6b, 0x46, 0xd3, 0x2d, 0x0a, 0xdf, 0xf9, 0x28, 0xf0, 0x6d, 0xd0,
		0x2a, 0x30, 0x3f, 0x8e, 0xf3, 0xc2, 0x51, 0xdf, 0xd6, 0xe2, 0xd8, 0x5a, 0x95, 0x47, 0x4c, 0x43,
		0x83, 0x06, 0x51, 0xaf, 0xcb, 0x5c, 0x86, 0x2f };

	uint8_t output_data[ 40 ];

	libcerror_error_t *error          = NULL;
	int result                        = 0;

#if defined( HAVE_FVDE_TEST_MEMORY )
	int number_of_malloc_fail_tests   = 1;
	int number_of_memcpy_fail_tests   = 1;
	int number_of_memset_fail_tests   = 2;
	int test_number                   = 0;
#endif

	/* Test regular cases
	 */
	result = libfvde_password_pbkdf2(
	          (uint8_t *) "password",
	          8,
	          (uint8_t *) "salt",
	          4,
	          1,
	          output_data,
	          32,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          output_data,
	          expected_data_iter1,
	          32 );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfvde_password_pbkdf2(
	          (uint8_t *) "password",
	          8,
	          (uint8_t *) "salt",
	          4,
	          2,
	          output_data,
	          40,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          output_data,
	          expected_data_iter2,
	          40 );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfvde_password_pbkdf2(
	          (uint8_t *) "password",
	          8,
	          (uint8_t *) "salt",
	          4,
	          2,
	          output_data,
	          16,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          output_data,
	          expected_data_iter2,
	          16 );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libfvde_password_pbkdf2(
	          NULL,
	          8,
	          (uint8_t *) "salt",
	          4,
	          2,
	          output_data,
	          16,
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

	result = libfvde_password_pbkdf2(
	          (uint8_t *) "password",
	          (size_t) SSIZE_MAX + 1,
	          (uint8_t *) "salt",
	          4,
	          2,
	          output_data,
	          16,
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

	result = libfvde_password_pbkdf2(
	          (uint8_t *) "password",
	          8,
	          NULL,
	          4,
	          2,
	          output_data,
	          16,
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

	result = libfvde_password_pbkdf2(
	          (uint8_t *) "password",
	          8,
	          (uint8_t *) "salt",
	          (size_t) MEMORY_MAXIMUM_ALLOCATION_SIZE,
	          2,
	          output_data,
	          16,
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

	result = libfvde_password_pbkdf2(
	          (uint8_t *) "password",
	          8,
	          (uint8_t *) "salt",
	          4,
	          0,
	          output_data,
	          16,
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

	result = libfvde_password_pbkdf2(
	          (uint8_t *) "password",
	          8,
	          (uint8_t *) "salt",
	          4,
	          2,
	          NULL,
	          16,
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

	result = libfvde_password_pbkdf2(
	          (uint8_t *) "password",
	          8,
	          (uint8_t *) "salt",
	          4,
	          2,
	          output_data,
	          (size_t) SSIZE_MAX + 1,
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

#if defined( HAVE_FVDE_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libfvde_password_pbkdf2 with malloc failing
		 */
		fvde_test_malloc_attempts_before_fail = test_number;

		result = libfvde_password_pbkdf2(
		          (uint8_t *) "password",
		          8,
		          (uint8_t *) "salt",
		          4,
		          2,
		          output_data,
		          40,
		          &error );

		if( fvde_test_malloc_attempts_before_fail != -1 )
		{
			fvde_test_malloc_attempts_before_fail = -1;
		}
		else
		{
			FVDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FVDE_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		/* Test libfvde_password_pbkdf2 with memset failing
		 */
		fvde_test_memset_attempts_before_fail = test_number;

		result = libfvde_password_pbkdf2(
		          (uint8_t *) "password",
		          8,
		          (uint8_t *) "salt",
		          4,
		          2,
		          output_data,
		          40,
		          &error );

		if( fvde_test_memset_attempts_before_fail != -1 )
		{
			fvde_test_memset_attempts_before_fail = -1;
		}
		else
		{
			FVDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FVDE_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < number_of_memcpy_fail_tests;
	     test_number++ )
	{
		/* Test libfvde_password_pbkdf2 with memcpy failing
		 */
		fvde_test_memcpy_attempts_before_fail = test_number;

		result = libfvde_password_pbkdf2(
		          (uint8_t *) "password",
		          8,
		          (uint8_t *) "salt",
		          4,
		          2,
		          output_data,
		          40,
		          &error );

		if( fvde_test_memcpy_attempts_before_fail != -1 )
		{
			fvde_test_memcpy_attempts_before_fail = -1;
		}
		else
		{
			FVDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FVDE_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_FVDE_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libfvde_password_copy_from_utf8_string function
 * Returns 1 if successful or 0 if not
 */
int fvde_test_password_copy_from_utf8_string(
     void )
{
	uint8_t invalid_utf8_string[ 2 ] = { 0xff, 0x00 };

	libcerror_error_t *error         = NULL;
	uint8_t *password                = NULL;
	size_t password_size             = 0;
	int result                       = 0;

#if defined( HAVE_FVDE_TEST_MEMORY )
	int number_of_malloc_fail_tests  = 1;
	int test_number                  = 0;
#endif

	/* Test regular cases
	 */
	result = libfvde_password_copy_from_utf8_string(
	          &password,
	          &password_size,
	          (uint8_t *) "password",
	          8,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "password",
	 password );

	FVDE_TEST_ASSERT_EQUAL_SIZE(
	 "password_size",
	 password_size,
	 (size_t) 9 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          password,
	          "password",
	          9 );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 password );

	password      = NULL;
	password_size = 0;

	/* Test error cases
	 */
	result = libfvde_password_copy_from_utf8_string(
	          NULL,
	          &password_size,
	          (uint8_t *) "password",
	          8,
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

	result = libfvde_password_copy_from_utf8_string(
	          &password,
	          NULL,
	          (uint8_t *) "password",
	          8,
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

	result = libfvde_password_copy_from_utf8_string(
	          &password,
	          &password_size,
	          NULL,
	          8,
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

	result = libfvde_password_copy_from_utf8_string(
	          &password,
	          &password_size,
	          (uint8_t *) "",
	          0,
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

	result = libfvde_password_copy_from_utf8_string(
	          &password,
	          &password_size,
	          invalid_utf8_string,
	          1,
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

#if defined( HAVE_FVDE_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libfvde_password_copy_from_utf8_string with malloc failing
		 */
		fvde_test_malloc_attempts_before_fail = test_number;

		result = libfvde_password_copy_from_utf8_string(
		          &password,
		          &password_size,
		          (uint8_t *) "password",
		          8,
		          &error );

		if( fvde_test_malloc_attempts_before_fail != -1 )
		{
			fvde_test_malloc_attempts_before_fail = -1;

			if( password != NULL )
			{
				memory_free(
				 password );

				password      = NULL;
				password_size = 0;
			}
		}
		else
		{
			FVDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FVDE_TEST_ASSERT_IS_NULL(
			 "password",
			 password );

			FVDE_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_FVDE_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( password != NULL )
	{
		memory_free(
		 password );
	}
	return( 0 );
}

/* Tests the libfvde_password_copy_from_utf16_string function
 * Returns 1 if successful or 0 if not
 */
int fvde_test_password_copy_from_utf16_string(
     void )
{
	uint16_t invalid_utf16_string[ 2 ] = { 0xd800, 0x0000 };
	uint16_t utf16_string[ 9 ]         = { 'p', 'a', 's', 's', 'w', 'o', 'r', 'd', 0 };

	libcerror_error_t *error           = NULL;
	uint8_t *password                  = NULL;
	size_t password_size               = 0;
	int result                         = 0;

#if defined( HAVE_FVDE_TEST_MEMORY )
	int number_of_malloc_fail_tests    = 1;
	int test_number                    = 0;
#endif

	/* Test regular cases
	 */
	result = libfvde_password_copy_from_utf16_string(
	          &password,
	          &password_size,
	          utf16_string,
	          8,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "password",
	 password );

	FVDE_TEST_ASSERT_EQUAL_SIZE(
	 "password_size",
	 password_size,
	 (size_t) 9 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          password,
	          "password",
	          9 );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 password );

	password      = NULL;
	password_size = 0;

	/* Test error cases
	 */
	result = libfvde_password_copy_from_utf16_string(
	          NULL,
	          &password_size,
	          utf16_string,
	          8,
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

	result = libfvde_password_copy_from_utf16_string(
	          &password,
	          NULL,
	          utf16_string,
	          8,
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

	result = libfvde_password_copy_from_utf16_string(
	          &password,
	          &password_size,
	          NULL,
	          8,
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

	result = libfvde_password_copy_from_utf16_string(
	          &password,
	          &password_size,
	          utf16_string,
	          0,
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

	result = libfvde_password_copy_from_utf16_string(
	          &password,
	          &password_size,
	          invalid_utf16_string,
	          1,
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

#if defined( HAVE_FVDE_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libfvde_password_copy_from_utf16_string with malloc failing
		 */
		fvde_test_malloc_attempts_before_fail = test_number;

		result = libfvde_password_copy_from_utf16_string(
		          &password,
		          &password_size,
		          utf16_string,
		          8,
		          &error );

		if( fvde_test_malloc_attempts_before_fail != -1 )
		{
			fvde_test_malloc_attempts_before_fail = -1;

			if( password != NULL )
			{
				memory_free(
				 password );

				password      = NULL;
				password_size = 0;
			}
		}
		else
		{
			FVDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FVDE_TEST_ASSERT_IS_NULL(
			 "password",
			 password );

			FVDE_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_FVDE_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( password != NULL )
	{
		memory_free(
		 password );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBFVDE_DLL_IMPORT ) */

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

#if defined( __GNUC__ ) && !defined( LIBFVDE_DLL_IMPORT )

	FVDE_TEST_RUN(
	 "libfvde_password_pbkdf2",
	 fvde_test_password_pbkdf2 );

	FVDE_TEST_RUN(
	 "libfvde_password_copy_from_utf8_string",
	 fvde_test_password_copy_from_utf8_string );

	FVDE_TEST_RUN(
	 "libfvde_password_copy_from_utf16_string",
	 fvde_test_password_copy_from_utf16_string );

#endif /* defined( __GNUC__ ) && !defined( LIBFVDE_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFVDE_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}
