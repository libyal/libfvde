/*
 * Library logical_volume_descriptor type test program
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

#include "fvde_test_libcdata.h"
#include "fvde_test_libcerror.h"
#include "fvde_test_libfvde.h"
#include "fvde_test_macros.h"
#include "fvde_test_memory.h"
#include "fvde_test_unused.h"

#include "../libfvde/libfvde_logical_volume_descriptor.h"
#include "../libfvde/libfvde_segment_descriptor.h"

#if defined( __GNUC__ ) && !defined( LIBFVDE_DLL_IMPORT )

/* Tests the libfvde_logical_volume_descriptor_initialize function
 * Returns 1 if successful or 0 if not
 */
int fvde_test_logical_volume_descriptor_initialize(
     void )
{
	libcerror_error_t *error                                       = NULL;
	libfvde_logical_volume_descriptor_t *logical_volume_descriptor = NULL;
	int result                                                     = 0;

#if defined( HAVE_FVDE_TEST_MEMORY )
	int number_of_malloc_fail_tests                                = 2;
	int number_of_memset_fail_tests                                = 1;
	int test_number                                                = 0;
#endif

	/* Test regular cases
	 */
	result = libfvde_logical_volume_descriptor_initialize(
	          &logical_volume_descriptor,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "logical_volume_descriptor",
	 logical_volume_descriptor );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvde_logical_volume_descriptor_free(
	          &logical_volume_descriptor,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "logical_volume_descriptor",
	 logical_volume_descriptor );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfvde_logical_volume_descriptor_initialize(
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

	logical_volume_descriptor = (libfvde_logical_volume_descriptor_t *) 0x12345678UL;

	result = libfvde_logical_volume_descriptor_initialize(
	          &logical_volume_descriptor,
	          &error );

	logical_volume_descriptor = NULL;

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
		/* Test libfvde_logical_volume_descriptor_initialize with malloc failing
		 */
		fvde_test_malloc_attempts_before_fail = test_number;

		result = libfvde_logical_volume_descriptor_initialize(
		          &logical_volume_descriptor,
		          &error );

		if( fvde_test_malloc_attempts_before_fail != -1 )
		{
			fvde_test_malloc_attempts_before_fail = -1;

			if( logical_volume_descriptor != NULL )
			{
				libfvde_logical_volume_descriptor_free(
				 &logical_volume_descriptor,
				 NULL );
			}
		}
		else
		{
			FVDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FVDE_TEST_ASSERT_IS_NULL(
			 "logical_volume_descriptor",
			 logical_volume_descriptor );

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
		/* Test libfvde_logical_volume_descriptor_initialize with memset failing
		 */
		fvde_test_memset_attempts_before_fail = test_number;

		result = libfvde_logical_volume_descriptor_initialize(
		          &logical_volume_descriptor,
		          &error );

		if( fvde_test_memset_attempts_before_fail != -1 )
		{
			fvde_test_memset_attempts_before_fail = -1;

			if( logical_volume_descriptor != NULL )
			{
				libfvde_logical_volume_descriptor_free(
				 &logical_volume_descriptor,
				 NULL );
			}
		}
		else
		{
			FVDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FVDE_TEST_ASSERT_IS_NULL(
			 "logical_volume_descriptor",
			 logical_volume_descriptor );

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
	if( logical_volume_descriptor != NULL )
	{
		libfvde_logical_volume_descriptor_free(
		 &logical_volume_descriptor,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfvde_logical_volume_descriptor_free function
 * Returns 1 if successful or 0 if not
 */
int fvde_test_logical_volume_descriptor_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfvde_logical_volume_descriptor_free(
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libfvde_logical_volume_descriptor_get_identifier function
 * Returns 1 if successful or 0 if not
 */
int fvde_test_logical_volume_descriptor_get_identifier(
     void )
{
	uint8_t expected_uuid_data[ 16 ] = {
		0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f, 0x10 };

	uint8_t uuid_data[ 16 ];

	libcerror_error_t *error                                       = NULL;
	libfvde_logical_volume_descriptor_t *logical_volume_descriptor = NULL;
	void *memcpy_result                                            = NULL;
	int result                                                     = 0;

#if defined( HAVE_FVDE_TEST_MEMORY )
	int number_of_memcpy_fail_tests                                = 1;
	int test_number                                                = 0;
#endif

	/* Initialize test
	 */
	result = libfvde_logical_volume_descriptor_initialize(
	          &logical_volume_descriptor,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "logical_volume_descriptor",
	 logical_volume_descriptor );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	memcpy_result = memory_copy(
	                 logical_volume_descriptor->identifier,
	                 expected_uuid_data,
	                16 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	/* Test regular cases
	 */
	result = libfvde_logical_volume_descriptor_get_identifier(
	          logical_volume_descriptor,
	          uuid_data,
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
	          uuid_data,
	          expected_uuid_data,
	          16 );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libfvde_logical_volume_descriptor_get_identifier(
	          NULL,
	          uuid_data,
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

	result = libfvde_logical_volume_descriptor_get_identifier(
	          logical_volume_descriptor,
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

	result = libfvde_logical_volume_descriptor_get_identifier(
	          logical_volume_descriptor,
	          uuid_data,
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

	result = libfvde_logical_volume_descriptor_get_identifier(
	          logical_volume_descriptor,
	          uuid_data,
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
	     test_number < number_of_memcpy_fail_tests;
	     test_number++ )
	{
		/* Test libfvde_logical_volume_descriptor_get_identifier with memcpy failing
		 */
		fvde_test_memcpy_attempts_before_fail = test_number;

		result = libfvde_logical_volume_descriptor_get_identifier(
		          logical_volume_descriptor,
		          uuid_data,
		          16,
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

	/* Clean up
	 */
	result = libfvde_logical_volume_descriptor_free(
	          &logical_volume_descriptor,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "logical_volume_descriptor",
	 logical_volume_descriptor );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( logical_volume_descriptor != NULL )
	{
		libfvde_logical_volume_descriptor_free(
		 &logical_volume_descriptor,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfvde_logical_volume_descriptor_get_family_identifier function
 * Returns 1 if successful or 0 if not
 */
int fvde_test_logical_volume_descriptor_get_family_identifier(
     void )
{
	uint8_t expected_uuid_data[ 16 ] = {
		0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0x1f, 0x20 };

	uint8_t uuid_data[ 16 ];

	libcerror_error_t *error                                       = NULL;
	libfvde_logical_volume_descriptor_t *logical_volume_descriptor = NULL;
	void *memcpy_result                                            = NULL;
	int result                                                     = 0;

#if defined( HAVE_FVDE_TEST_MEMORY )
	int number_of_memcpy_fail_tests                                = 1;
	int test_number                                                = 0;
#endif

	/* Initialize test
	 */
	result = libfvde_logical_volume_descriptor_initialize(
	          &logical_volume_descriptor,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "logical_volume_descriptor",
	 logical_volume_descriptor );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	memcpy_result = memory_copy(
	                 logical_volume_descriptor->family_identifier,
	                 expected_uuid_data,
	                16 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	/* Test regular cases
	 */
	result = libfvde_logical_volume_descriptor_get_family_identifier(
	          logical_volume_descriptor,
	          uuid_data,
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
	          uuid_data,
	          expected_uuid_data,
	          16 );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libfvde_logical_volume_descriptor_get_family_identifier(
	          NULL,
	          uuid_data,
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

	result = libfvde_logical_volume_descriptor_get_family_identifier(
	          logical_volume_descriptor,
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

	result = libfvde_logical_volume_descriptor_get_family_identifier(
	          logical_volume_descriptor,
	          uuid_data,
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

	result = libfvde_logical_volume_descriptor_get_family_identifier(
	          logical_volume_descriptor,
	          uuid_data,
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
	     test_number < number_of_memcpy_fail_tests;
	     test_number++ )
	{
		/* Test libfvde_logical_volume_descriptor_get_family_identifier with memcpy failing
		 */
		fvde_test_memcpy_attempts_before_fail = test_number;

		result = libfvde_logical_volume_descriptor_get_family_identifier(
		          logical_volume_descriptor,
		          uuid_data,
		          16,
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

	/* Clean up
	 */
	result = libfvde_logical_volume_descriptor_free(
	          &logical_volume_descriptor,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "logical_volume_descriptor",
	 logical_volume_descriptor );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( logical_volume_descriptor != NULL )
	{
		libfvde_logical_volume_descriptor_free(
		 &logical_volume_descriptor,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfvde_logical_volume_descriptor_get_utf8_name_size and
 * libfvde_logical_volume_descriptor_get_utf8_name functions
 * Returns 1 if successful or 0 if not
 */
int fvde_test_logical_volume_descriptor_get_utf8_name(
     void )
{
	uint8_t utf8_string[ 32 ];

	libcerror_error_t *error                                       = NULL;
	libfvde_logical_volume_descriptor_t *logical_volume_descriptor = NULL;
	void *memcpy_result                                            = NULL;
	size_t utf8_string_size                                        = 0;
	int result                                                     = 0;

	/* Initialize test
	 */
	result = libfvde_logical_volume_descriptor_initialize(
	          &logical_volume_descriptor,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "logical_volume_descriptor",
	 logical_volume_descriptor );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test when name is not set
	 */
	result = libfvde_logical_volume_descriptor_get_utf8_name_size(
	          logical_volume_descriptor,
	          &utf8_string_size,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvde_logical_volume_descriptor_get_utf8_name(
	          logical_volume_descriptor,
	          utf8_string,
	          32,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Set name
	 */
	logical_volume_descriptor->name = (uint8_t *) memory_allocate(
	                                               13 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "logical_volume_descriptor->name",
	 logical_volume_descriptor->name );

	memcpy_result = memory_copy(
	                 logical_volume_descriptor->name,
	                 "Macintosh HD",
	                13 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	logical_volume_descriptor->name_size = 13;

	/* Test regular cases
	 */
	result = libfvde_logical_volume_descriptor_get_utf8_name_size(
	          logical_volume_descriptor,
	          &utf8_string_size,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size",
	 utf8_string_size,
	 (size_t) 13 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvde_logical_volume_descriptor_get_utf8_name(
	          logical_volume_descriptor,
	          utf8_string,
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
	          utf8_string,
	          "Macintosh HD",
	          13 );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libfvde_logical_volume_descriptor_get_utf8_name_size(
	          NULL,
	          &utf8_string_size,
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

	result = libfvde_logical_volume_descriptor_get_utf8_name_size(
	          logical_volume_descriptor,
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

	result = libfvde_logical_volume_descriptor_get_utf8_name(
	          NULL,
	          utf8_string,
	          32,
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

	result = libfvde_logical_volume_descriptor_get_utf8_name(
	          logical_volume_descriptor,
	          NULL,
	          32,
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

	/* Clean up
	 */
	result = libfvde_logical_volume_descriptor_free(
	          &logical_volume_descriptor,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "logical_volume_descriptor",
	 logical_volume_descriptor );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( logical_volume_descriptor != NULL )
	{
		libfvde_logical_volume_descriptor_free(
		 &logical_volume_descriptor,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfvde_logical_volume_descriptor_get_utf16_name_size and
 * libfvde_logical_volume_descriptor_get_utf16_name functions
 * Returns 1 if successful or 0 if not
 */
int fvde_test_logical_volume_descriptor_get_utf16_name(
     void )
{
	uint16_t expected_utf16_string[ 13 ] = {
		'M', 'a', 'c', 'i', 'n', 't', 'o', 's', 'h', ' ', 'H', 'D', 0 };

	uint16_t utf16_string[ 32 ];

	libcerror_error_t *error                                       = NULL;
	libfvde_logical_volume_descriptor_t *logical_volume_descriptor = NULL;
	void *memcpy_result                                            = NULL;
	size_t utf16_string_size                                       = 0;
	int result                                                     = 0;

	/* Initialize test
	 */
	result = libfvde_logical_volume_descriptor_initialize(
	          &logical_volume_descriptor,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "logical_volume_descriptor",
	 logical_volume_descriptor );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test when name is not set
	 */
	result = libfvde_logical_volume_descriptor_get_utf16_name_size(
	          logical_volume_descriptor,
	          &utf16_string_size,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvde_logical_volume_descriptor_get_utf16_name(
	          logical_volume_descriptor,
	          utf16_string,
	          32,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Set name
	 */
	logical_volume_descriptor->name = (uint8_t *) memory_allocate(
	                                               13 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "logical_volume_descriptor->name",
	 logical_volume_descriptor->name );

	memcpy_result = memory_copy(
	                 logical_volume_descriptor->name,
	                 "Macintosh HD",
	                13 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	logical_volume_descriptor->name_size = 13;

	/* Test regular cases
	 */
	result = libfvde_logical_volume_descriptor_get_utf16_name_size(
	          logical_volume_descriptor,
	          &utf16_string_size,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_EQUAL_SIZE(
	 "utf16_string_size",
	 utf16_string_size,
	 (size_t) 13 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvde_logical_volume_descriptor_get_utf16_name(
	          logical_volume_descriptor,
	          utf16_string,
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
	          utf16_string,
	          expected_utf16_string,
	          sizeof( expected_utf16_string ) );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libfvde_logical_volume_descriptor_get_utf16_name_size(
	          NULL,
	          &utf16_string_size,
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

	result = libfvde_logical_volume_descriptor_get_utf16_name_size(
	          logical_volume_descriptor,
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

	result = libfvde_logical_volume_descriptor_get_utf16_name(
	          NULL,
	          utf16_string,
	          32,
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

	result = libfvde_logical_volume_descriptor_get_utf16_name(
	          logical_volume_descriptor,
	          NULL,
	          32,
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

	/* Clean up
	 */
	result = libfvde_logical_volume_descriptor_free(
	          &logical_volume_descriptor,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "logical_volume_descriptor",
	 logical_volume_descriptor );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( logical_volume_descriptor != NULL )
	{
		libfvde_logical_volume_descriptor_free(
		 &logical_volume_descriptor,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfvde_logical_volume_descriptor_get_size function
 * Returns 1 if successful or 0 if not
 */
int fvde_test_logical_volume_descriptor_get_size(
     void )
{
	libcerror_error_t *error                                       = NULL;
	libfvde_logical_volume_descriptor_t *logical_volume_descriptor = NULL;
	size64_t size                                                  = 0;
	int result                                                     = 0;

	/* Initialize test
	 */
	result = libfvde_logical_volume_descriptor_initialize(
	          &logical_volume_descriptor,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "logical_volume_descriptor",
	 logical_volume_descriptor );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	logical_volume_descriptor->size = 1048576;

	/* Test regular cases
	 */
	result = libfvde_logical_volume_descriptor_get_size(
	          logical_volume_descriptor,
	          &size,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 size,
	 (uint64_t) 1048576 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfvde_logical_volume_descriptor_get_size(
	          NULL,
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

	result = libfvde_logical_volume_descriptor_get_size(
	          logical_volume_descriptor,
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

	/* Clean up
	 */
	result = libfvde_logical_volume_descriptor_free(
	          &logical_volume_descriptor,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "logical_volume_descriptor",
	 logical_volume_descriptor );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( logical_volume_descriptor != NULL )
	{
		libfvde_logical_volume_descriptor_free(
		 &logical_volume_descriptor,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfvde_logical_volume_descriptor_get_first_block_number,
 * libfvde_logical_volume_descriptor_get_last_block_number,
 * libfvde_logical_volume_descriptor_get_number_of_segment_descriptors, and
 * libfvde_logical_volume_descriptor_get_segment_descriptor_by_index functions
 * Returns 1 if successful or 0 if not
 */
int fvde_test_logical_volume_descriptor_get_segments(
     void )
{
	libcerror_error_t *error                                       = NULL;
	libfvde_logical_volume_descriptor_t *logical_volume_descriptor = NULL;
	libfvde_segment_descriptor_t *retrieved_segment_descriptor     = NULL;
	libfvde_segment_descriptor_t *segment_descriptor               = NULL;
	uint64_t block_number                                          = 0;
	uint16_t volume_index                                          = 0;
	int entry_index                                                = 0;
	int number_of_segment_descriptors                              = 0;
	int result                                                     = 0;

	/* Initialize test
	 */
	result = libfvde_logical_volume_descriptor_initialize(
	          &logical_volume_descriptor,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "logical_volume_descriptor",
	 logical_volume_descriptor );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test empty segment descriptors error cases
	 */
	result = libfvde_logical_volume_descriptor_get_first_block_number(
	          logical_volume_descriptor,
	          &volume_index,
	          &block_number,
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

	result = libfvde_logical_volume_descriptor_get_last_block_number(
	          logical_volume_descriptor,
	          &volume_index,
	          &block_number,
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

	/* Append a segment descriptor
	 */
	result = libfvde_segment_descriptor_initialize(
	          &segment_descriptor,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "segment_descriptor",
	 segment_descriptor );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	segment_descriptor->physical_volume_index = 1;
	segment_descriptor->physical_block_number = 100;
	segment_descriptor->number_of_blocks      = 50;

	logical_volume_descriptor->base_physical_block_number = 10;

	result = libcdata_array_append_entry(
	          logical_volume_descriptor->segment_descriptors,
	          &entry_index,
	          (intptr_t *) segment_descriptor,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	segment_descriptor = NULL;

	/* Test regular cases
	 */
	result = libfvde_logical_volume_descriptor_get_first_block_number(
	          logical_volume_descriptor,
	          &volume_index,
	          &block_number,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_EQUAL_UINT16(
	 "volume_index",
	 volume_index,
	 (uint16_t) 1 );

	FVDE_TEST_ASSERT_EQUAL_UINT64(
	 "block_number",
	 block_number,
	 (uint64_t) 110 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvde_logical_volume_descriptor_get_last_block_number(
	          logical_volume_descriptor,
	          &volume_index,
	          &block_number,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_EQUAL_UINT16(
	 "volume_index",
	 volume_index,
	 (uint16_t) 1 );

	FVDE_TEST_ASSERT_EQUAL_UINT64(
	 "block_number",
	 block_number,
	 (uint64_t) 160 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvde_logical_volume_descriptor_get_number_of_segment_descriptors(
	          logical_volume_descriptor,
	          &number_of_segment_descriptors,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "number_of_segment_descriptors",
	 number_of_segment_descriptors,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvde_logical_volume_descriptor_get_segment_descriptor_by_index(
	          logical_volume_descriptor,
	          0,
	          &retrieved_segment_descriptor,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "retrieved_segment_descriptor",
	 retrieved_segment_descriptor );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfvde_logical_volume_descriptor_get_first_block_number(
	          NULL,
	          &volume_index,
	          &block_number,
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

	result = libfvde_logical_volume_descriptor_get_first_block_number(
	          logical_volume_descriptor,
	          NULL,
	          &block_number,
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

	result = libfvde_logical_volume_descriptor_get_first_block_number(
	          logical_volume_descriptor,
	          &volume_index,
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

	result = libfvde_logical_volume_descriptor_get_last_block_number(
	          NULL,
	          &volume_index,
	          &block_number,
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

	result = libfvde_logical_volume_descriptor_get_last_block_number(
	          logical_volume_descriptor,
	          NULL,
	          &block_number,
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

	result = libfvde_logical_volume_descriptor_get_last_block_number(
	          logical_volume_descriptor,
	          &volume_index,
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

	result = libfvde_logical_volume_descriptor_get_number_of_segment_descriptors(
	          NULL,
	          &number_of_segment_descriptors,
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

	result = libfvde_logical_volume_descriptor_get_number_of_segment_descriptors(
	          logical_volume_descriptor,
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

	result = libfvde_logical_volume_descriptor_get_segment_descriptor_by_index(
	          NULL,
	          0,
	          &retrieved_segment_descriptor,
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

	result = libfvde_logical_volume_descriptor_get_segment_descriptor_by_index(
	          logical_volume_descriptor,
	          -1,
	          &retrieved_segment_descriptor,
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

	/* Clean up
	 */
	result = libfvde_logical_volume_descriptor_free(
	          &logical_volume_descriptor,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "logical_volume_descriptor",
	 logical_volume_descriptor );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( segment_descriptor != NULL )
	{
		libfvde_segment_descriptor_free(
		 &segment_descriptor,
		 NULL );
	}
	if( logical_volume_descriptor != NULL )
	{
		libfvde_logical_volume_descriptor_free(
		 &logical_volume_descriptor,
		 NULL );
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
	 "libfvde_logical_volume_descriptor_initialize",
	 fvde_test_logical_volume_descriptor_initialize );

	FVDE_TEST_RUN(
	 "libfvde_logical_volume_descriptor_free",
	 fvde_test_logical_volume_descriptor_free );

	FVDE_TEST_RUN(
	 "libfvde_logical_volume_descriptor_get_identifier",
	 fvde_test_logical_volume_descriptor_get_identifier );

	FVDE_TEST_RUN(
	 "libfvde_logical_volume_descriptor_get_family_identifier",
	 fvde_test_logical_volume_descriptor_get_family_identifier );

	FVDE_TEST_RUN(
	 "libfvde_logical_volume_descriptor_get_utf8_name",
	 fvde_test_logical_volume_descriptor_get_utf8_name );

	FVDE_TEST_RUN(
	 "libfvde_logical_volume_descriptor_get_utf16_name",
	 fvde_test_logical_volume_descriptor_get_utf16_name );

	FVDE_TEST_RUN(
	 "libfvde_logical_volume_descriptor_get_size",
	 fvde_test_logical_volume_descriptor_get_size );

	FVDE_TEST_RUN(
	 "libfvde_logical_volume_descriptor_get_segments",
	 fvde_test_logical_volume_descriptor_get_segments );

#endif /* defined( __GNUC__ ) && !defined( LIBFVDE_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFVDE_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}

