/*
 * Library metadata_block type test program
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
#include <byte_stream.h>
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

#include "../libfvde/libfvde_checksum.h"
#include "../libfvde/libfvde_metadata_block.h"

#if defined( __GNUC__ ) && !defined( LIBFVDE_DLL_IMPORT )

/* Tests the libfvde_metadata_block_initialize function
 * Returns 1 if successful or 0 if not
 */
int fvde_test_metadata_block_initialize(
     void )
{
	libcerror_error_t *error                 = NULL;
	libfvde_metadata_block_t *metadata_block = NULL;
	int result                               = 0;

#if defined( HAVE_FVDE_TEST_MEMORY )
	int number_of_malloc_fail_tests          = 1;
	int number_of_memset_fail_tests          = 1;
	int test_number                          = 0;
#endif

	/* Test regular cases
	 */
	result = libfvde_metadata_block_initialize(
	          &metadata_block,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "metadata_block",
	 metadata_block );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvde_metadata_block_free(
	          &metadata_block,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "metadata_block",
	 metadata_block );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfvde_metadata_block_initialize(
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

	metadata_block = (libfvde_metadata_block_t *) 0x12345678UL;

	result = libfvde_metadata_block_initialize(
	          &metadata_block,
	          &error );

	metadata_block = NULL;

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
		/* Test libfvde_metadata_block_initialize with malloc failing
		 */
		fvde_test_malloc_attempts_before_fail = test_number;

		result = libfvde_metadata_block_initialize(
		          &metadata_block,
		          &error );

		if( fvde_test_malloc_attempts_before_fail != -1 )
		{
			fvde_test_malloc_attempts_before_fail = -1;

			if( metadata_block != NULL )
			{
				libfvde_metadata_block_free(
				 &metadata_block,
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
			 "metadata_block",
			 metadata_block );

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
		/* Test libfvde_metadata_block_initialize with memset failing
		 */
		fvde_test_memset_attempts_before_fail = test_number;

		result = libfvde_metadata_block_initialize(
		          &metadata_block,
		          &error );

		if( fvde_test_memset_attempts_before_fail != -1 )
		{
			fvde_test_memset_attempts_before_fail = -1;

			if( metadata_block != NULL )
			{
				libfvde_metadata_block_free(
				 &metadata_block,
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
			 "metadata_block",
			 metadata_block );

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
	if( metadata_block != NULL )
	{
		libfvde_metadata_block_free(
		 &metadata_block,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfvde_metadata_block_free function
 * Returns 1 if successful or 0 if not
 */
int fvde_test_metadata_block_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfvde_metadata_block_free(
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

/* Tests the libfvde_metadata_block_check_for_empty_block function
 * Returns 1 if successful or 0 if not
 */
int fvde_test_metadata_block_check_for_empty_block(
     void )
{
	uint8_t block_data[ 64 ];

	libcerror_error_t *error = NULL;
	void *memset_result      = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	memset_result = memory_set(
	                 block_data,
	                 0,
	                64 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	result = libfvde_metadata_block_check_for_empty_block(
	          block_data,
	          64,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test unaligned start with empty block
	 */
	result = libfvde_metadata_block_check_for_empty_block(
	          &( block_data[ 1 ] ),
	          63,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test non-empty in initial unaligned prefix
	 */
	block_data[ 2 ] = 0x01;

	result = libfvde_metadata_block_check_for_empty_block(
	          &( block_data[ 1 ] ),
	          63,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	block_data[ 2 ] = 0x00;

	/* Test non-empty in aligned index prefix
	 */
	block_data[ 1 ] = 0x01;

	result = libfvde_metadata_block_check_for_empty_block(
	          block_data,
	          64,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	block_data[ 1 ] = 0x00;

	/* Test non-empty in aligned middle
	 */
	block_data[ 24 ] = 0x01;

	result = libfvde_metadata_block_check_for_empty_block(
	          block_data,
	          64,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	block_data[ 24 ] = 0x00;

	/* Test non-empty in trailing bytes
	 */
	block_data[ 63 ] = 0x01;

	result = libfvde_metadata_block_check_for_empty_block(
	          block_data,
	          64,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test small block (<= 2 * sizeof( libfvde_aligned_t ))
	 */
	result = libfvde_metadata_block_check_for_empty_block(
	          block_data,
	          8,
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
	result = libfvde_metadata_block_check_for_empty_block(
	          NULL,
	          64,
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

	result = libfvde_metadata_block_check_for_empty_block(
	          block_data,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libfvde_metadata_block_read_data function
 * Returns 1 if successful or 0 if not
 */
int fvde_test_metadata_block_read_data(
     void )
{
	uint8_t block_data[ 8192 ];

	libcerror_error_t *error                 = NULL;
	libfvde_metadata_block_t *metadata_block = NULL;
	void *memcpy_result                      = NULL;
	void *memset_result                      = NULL;
	uint32_t checksum                        = 0;
	int result                               = 0;

	/* Initialize test
	 */
	result = libfvde_metadata_block_initialize(
	          &metadata_block,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "metadata_block",
	 metadata_block );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Build a valid 8192-byte metadata block
	 */
	memset_result = memory_set(
	                 block_data,
	                 0,
	                8192 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	byte_stream_copy_from_uint32_little_endian(
	 &( block_data[ 4 ] ),
	 0xffffffffUL );

	byte_stream_copy_from_uint16_little_endian(
	 &( block_data[ 8 ] ),
	 1 );

	byte_stream_copy_from_uint16_little_endian(
	 &( block_data[ 10 ] ),
	 0x0010 );

	byte_stream_copy_from_uint32_little_endian(
	 &( block_data[ 48 ] ),
	 8192 );

	result = libfvde_checksum_calculate_weak_crc32(
	          &checksum,
	          &( block_data[ 8 ] ),
	          8184,
	          0xffffffffUL,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	byte_stream_copy_from_uint32_little_endian(
	 &( block_data[ 0 ] ),
	 checksum );

	/* Test regular cases
	 */
	result = libfvde_metadata_block_read_data(
	          metadata_block,
	          block_data,
	          8192,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_EQUAL_UINT16(
	 "metadata_block->type",
	 metadata_block->type,
	 (uint16_t) 0x0010 );

	FVDE_TEST_ASSERT_EQUAL_UINT8(
	 "metadata_block->is_lvf_wiped",
	 metadata_block->is_lvf_wiped,
	 (uint8_t) 0 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test LVFwiped block
	 */
	memcpy_result = memory_copy(
	                 block_data,
	                 "LVFwiped",
	                8 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	result = libfvde_metadata_block_read_data(
	          metadata_block,
	          block_data,
	          8192,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_EQUAL_UINT8(
	 "metadata_block->is_lvf_wiped",
	 metadata_block->is_lvf_wiped,
	 (uint8_t) 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfvde_metadata_block_read_data(
	          NULL,
	          block_data,
	          8192,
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

	result = libfvde_metadata_block_read_data(
	          metadata_block,
	          NULL,
	          8192,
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

	result = libfvde_metadata_block_read_data(
	          metadata_block,
	          block_data,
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

	result = libfvde_metadata_block_read_data(
	          metadata_block,
	          block_data,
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

	/* Test unsupported block size
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( block_data[ 48 ] ),
	 4096 );

	result = libfvde_metadata_block_read_data(
	          metadata_block,
	          block_data,
	          8192,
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

	/* Test unsupported initial value
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( block_data[ 48 ] ),
	 8192 );

	byte_stream_copy_from_uint32_little_endian(
	 &( block_data[ 0 ] ),
	 checksum );

	byte_stream_copy_from_uint32_little_endian(
	 &( block_data[ 4 ] ),
	 0x12345678UL );

	result = libfvde_metadata_block_read_data(
	          metadata_block,
	          block_data,
	          8192,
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

	/* Test checksum mismatch
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( block_data[ 4 ] ),
	 0xffffffffUL );

	byte_stream_copy_from_uint32_little_endian(
	 &( block_data[ 0 ] ),
	 checksum ^ 0x00000001UL );

	result = libfvde_metadata_block_read_data(
	          metadata_block,
	          block_data,
	          8192,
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
	result = libfvde_metadata_block_free(
	          &metadata_block,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "metadata_block",
	 metadata_block );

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
	if( metadata_block != NULL )
	{
		libfvde_metadata_block_free(
		 &metadata_block,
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
	 "libfvde_metadata_block_initialize",
	 fvde_test_metadata_block_initialize );

	FVDE_TEST_RUN(
	 "libfvde_metadata_block_free",
	 fvde_test_metadata_block_free );

	FVDE_TEST_RUN(
	 "libfvde_metadata_block_check_for_empty_block",
	 fvde_test_metadata_block_check_for_empty_block );

	FVDE_TEST_RUN(
	 "libfvde_metadata_block_read_data",
	 fvde_test_metadata_block_read_data );

#endif /* defined( __GNUC__ ) && !defined( LIBFVDE_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFVDE_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}

