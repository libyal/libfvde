/*
 * Library metadata type test program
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
#include <narrow_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fvde_test_libbfio.h"
#include "fvde_test_libcerror.h"
#include "fvde_test_libfvde.h"
#include "fvde_test_macros.h"
#include "fvde_test_memory.h"
#include "fvde_test_unused.h"

#include "../libfvde/libfvde_checksum.h"
#include "../libfvde/libfvde_io_handle.h"
#include "../libfvde/libfvde_metadata.h"
#include "../libfvde/libfvde_physical_volume_descriptor.h"

uint8_t fvde_test_metadata_volume_group_plist_data1[ 358 ] = {
	0x3c, 0x64, 0x69, 0x63, 0x74, 0x3e, 0x3c, 0x6b, 0x65, 0x79, 0x3e, 0x63, 0x6f, 0x6d, 0x2e, 0x61,
	0x70, 0x70, 0x6c, 0x65, 0x2e, 0x63, 0x6f, 0x72, 0x65, 0x73, 0x74, 0x6f, 0x72, 0x61, 0x67, 0x65,
	0x2e, 0x6c, 0x61, 0x62, 0x65, 0x6c, 0x2e, 0x73, 0x65, 0x71, 0x75, 0x65, 0x6e, 0x63, 0x65, 0x3c,
	0x2f, 0x6b, 0x65, 0x79, 0x3e, 0x3c, 0x69, 0x6e, 0x74, 0x65, 0x67, 0x65, 0x72, 0x20, 0x73, 0x69,
	0x7a, 0x65, 0x3d, 0x22, 0x33, 0x32, 0x22, 0x3e, 0x30, 0x78, 0x31, 0x3c, 0x2f, 0x69, 0x6e, 0x74,
	0x65, 0x67, 0x65, 0x72, 0x3e, 0x3c, 0x6b, 0x65, 0x79, 0x3e, 0x63, 0x6f, 0x6d, 0x2e, 0x61, 0x70,
	0x70, 0x6c, 0x65, 0x2e, 0x63, 0x6f, 0x72, 0x65, 0x73, 0x74, 0x6f, 0x72, 0x61, 0x67, 0x65, 0x2e,
	0x6c, 0x76, 0x67, 0x2e, 0x75, 0x75, 0x69, 0x64, 0x3c, 0x2f, 0x6b, 0x65, 0x79, 0x3e, 0x3c, 0x73,
	0x74, 0x72, 0x69, 0x6e, 0x67, 0x3e, 0x55, 0x55, 0x49, 0x44, 0x5f, 0x57, 0x41, 0x53, 0x5f, 0x53,
	0x4e, 0x49, 0x50, 0x50, 0x45, 0x44, 0x3c, 0x2f, 0x73, 0x74, 0x72, 0x69, 0x6e, 0x67, 0x3e, 0x3c,
	0x6b, 0x65, 0x79, 0x3e, 0x63, 0x6f, 0x6d, 0x2e, 0x61, 0x70, 0x70, 0x6c, 0x65, 0x2e, 0x63, 0x6f,
	0x72, 0x65, 0x73, 0x74, 0x6f, 0x72, 0x61, 0x67, 0x65, 0x2e, 0x6c, 0x76, 0x67, 0x2e, 0x6e, 0x61,
	0x6d, 0x65, 0x3c, 0x2f, 0x6b, 0x65, 0x79, 0x3e, 0x3c, 0x73, 0x74, 0x72, 0x69, 0x6e, 0x67, 0x3e,
	0x4d, 0x61, 0x63, 0x69, 0x6e, 0x74, 0x6f, 0x73, 0x68, 0x20, 0x48, 0x44, 0x3c, 0x2f, 0x73, 0x74,
	0x72, 0x69, 0x6e, 0x67, 0x3e, 0x3c, 0x6b, 0x65, 0x79, 0x3e, 0x63, 0x6f, 0x6d, 0x2e, 0x61, 0x70,
	0x70, 0x6c, 0x65, 0x2e, 0x63, 0x6f, 0x72, 0x65, 0x73, 0x74, 0x6f, 0x72, 0x61, 0x67, 0x65, 0x2e,
	0x6c, 0x76, 0x67, 0x2e, 0x70, 0x68, 0x79, 0x73, 0x69, 0x63, 0x61, 0x6c, 0x56, 0x6f, 0x6c, 0x75,
	0x6d, 0x65, 0x73, 0x3c, 0x2f, 0x6b, 0x65, 0x79, 0x3e, 0x3c, 0x61, 0x72, 0x72, 0x61, 0x79, 0x3e,
	0x3c, 0x73, 0x74, 0x72, 0x69, 0x6e, 0x67, 0x3e, 0x37, 0x35, 0x37, 0x37, 0x41, 0x34, 0x38, 0x36,
	0x2d, 0x38, 0x46, 0x39, 0x34, 0x2d, 0x34, 0x37, 0x46, 0x30, 0x2d, 0x41, 0x42, 0x46, 0x32, 0x2d,
	0x44, 0x44, 0x46, 0x31, 0x38, 0x41, 0x35, 0x43, 0x44, 0x41, 0x39, 0x41, 0x3c, 0x2f, 0x73, 0x74,
	0x72, 0x69, 0x6e, 0x67, 0x3e, 0x3c, 0x2f, 0x61, 0x72, 0x72, 0x61, 0x79, 0x3e, 0x3c, 0x2f, 0x64,
	0x69, 0x63, 0x74, 0x3e, 0x0a, 0x00 };

#if defined( __GNUC__ ) && !defined( LIBFVDE_DLL_IMPORT )

/* Tests the libfvde_metadata_initialize function
 * Returns 1 if successful or 0 if not
 */
int fvde_test_metadata_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	libfvde_metadata_t *metadata    = NULL;
	int result                      = 0;

#if defined( HAVE_FVDE_TEST_MEMORY )
	int number_of_malloc_fail_tests = 2;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = libfvde_metadata_initialize(
	          &metadata,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "metadata",
	 metadata );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvde_metadata_free(
	          &metadata,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "metadata",
	 metadata );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfvde_metadata_initialize(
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

	metadata = (libfvde_metadata_t *) 0x12345678UL;

	result = libfvde_metadata_initialize(
	          &metadata,
	          &error );

	metadata = NULL;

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
		/* Test libfvde_metadata_initialize with malloc failing
		 */
		fvde_test_malloc_attempts_before_fail = test_number;

		result = libfvde_metadata_initialize(
		          &metadata,
		          &error );

		if( fvde_test_malloc_attempts_before_fail != -1 )
		{
			fvde_test_malloc_attempts_before_fail = -1;

			if( metadata != NULL )
			{
				libfvde_metadata_free(
				 &metadata,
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
			 "metadata",
			 metadata );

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
		/* Test libfvde_metadata_initialize with memset failing
		 */
		fvde_test_memset_attempts_before_fail = test_number;

		result = libfvde_metadata_initialize(
		          &metadata,
		          &error );

		if( fvde_test_memset_attempts_before_fail != -1 )
		{
			fvde_test_memset_attempts_before_fail = -1;

			if( metadata != NULL )
			{
				libfvde_metadata_free(
				 &metadata,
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
			 "metadata",
			 metadata );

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
	if( metadata != NULL )
	{
		libfvde_metadata_free(
		 &metadata,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfvde_metadata_free function
 * Returns 1 if successful or 0 if not
 */
int fvde_test_metadata_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfvde_metadata_free(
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

/* Tests the libfvde_metadata_read_type_0x0011 function
 * Returns 1 if successful or 0 if not
 */
int fvde_test_metadata_read_type_0x0011(
     void )
{
	uint8_t block_data[ 8128 ];

	libcerror_error_t *error       = NULL;
	libfvde_io_handle_t *io_handle = NULL;
	libfvde_metadata_t *metadata   = NULL;
	void *memcpy_result            = NULL;
	void *memset_result            = NULL;
	int result                     = 0;

	/* Initialize test
	 */
	result = libfvde_io_handle_initialize(
	          &io_handle,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	io_handle->block_size    = 4096;
	io_handle->metadata_size = 8192;

	result = libfvde_metadata_initialize(
	          &metadata,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "metadata",
	 metadata );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Prepare a valid type 0x0011 block payload
	 */
	memset_result = memory_set(
	                 block_data,
	                 0,
	                8128 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	byte_stream_copy_from_uint32_little_endian(
	 block_data,
	 8192 );

	byte_stream_copy_from_uint32_little_endian(
	 &( block_data[ 156 ] ),
	 320 );

	byte_stream_copy_from_uint32_little_endian(
	 &( block_data[ 160 ] ),
	 384 );

	byte_stream_copy_from_uint16_little_endian(
	 &( block_data[ 174 ] ),
	 1 );

	byte_stream_copy_from_uint32_little_endian(
	 &( block_data[ 184 ] ),
	 1 );

	byte_stream_copy_from_uint64_little_endian(
	 &( block_data[ 256 + 8 ] ),
	 (uint64_t) 2 );

	byte_stream_copy_from_uint64_little_endian(
	 &( block_data[ 256 + 32 ] ),
	 ( (uint64_t) 1 << 48 ) | 10 );

	byte_stream_copy_from_uint64_little_endian(
	 &( block_data[ 256 + 40 ] ),
	 ( (uint64_t) 2 << 48 ) | 20 );

	memcpy_result = memory_copy(
	                 &( block_data[ 320 ] ),
	                 fvde_test_metadata_volume_group_plist_data1,
	                358 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	/* Test regular cases
	 */
	result = libfvde_metadata_read_type_0x0011(
	          metadata,
	          io_handle,
	          42,
	          block_data,
	          8128,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FVDE_TEST_ASSERT_EQUAL_UINT64(
	 "metadata->transaction_identifier",
	 metadata->transaction_identifier,
	 (uint64_t) 42 );

	FVDE_TEST_ASSERT_EQUAL_UINT16(
	 "metadata->physical_volume_index",
	 metadata->physical_volume_index,
	 (uint16_t) 1 );

	FVDE_TEST_ASSERT_EQUAL_UINT64(
	 "metadata->encrypted_metadata_size",
	 metadata->encrypted_metadata_size,
	 (uint64_t) 8192 );

	FVDE_TEST_ASSERT_EQUAL_UINT16(
	 "metadata->encrypted_metadata1_volume_index",
	 metadata->encrypted_metadata1_volume_index,
	 (uint16_t) 1 );

	FVDE_TEST_ASSERT_EQUAL_UINT64(
	 "metadata->encrypted_metadata1_offset",
	 metadata->encrypted_metadata1_offset,
	 (uint64_t) 40960 );

	FVDE_TEST_ASSERT_EQUAL_UINT16(
	 "metadata->encrypted_metadata2_volume_index",
	 metadata->encrypted_metadata2_volume_index,
	 (uint16_t) 2 );

	FVDE_TEST_ASSERT_EQUAL_UINT64(
	 "metadata->encrypted_metadata2_offset",
	 metadata->encrypted_metadata2_offset,
	 (uint64_t) 81920 );

	/* Test error cases
	 */
	result = libfvde_metadata_read_type_0x0011(
	          NULL,
	          io_handle,
	          42,
	          block_data,
	          8128,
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

	result = libfvde_metadata_read_type_0x0011(
	          metadata,
	          NULL,
	          42,
	          block_data,
	          8128,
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

	result = libfvde_metadata_read_type_0x0011(
	          metadata,
	          io_handle,
	          42,
	          NULL,
	          8128,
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

	result = libfvde_metadata_read_type_0x0011(
	          metadata,
	          io_handle,
	          42,
	          block_data,
	          191,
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

	result = libfvde_metadata_read_type_0x0011(
	          metadata,
	          io_handle,
	          42,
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

	/* Test with volume group name already set
	 */
	result = libfvde_metadata_read_type_0x0011(
	          metadata,
	          io_handle,
	          42,
	          block_data,
	          8128,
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

	/* Test number of entries out of bounds
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( block_data[ 184 ] ),
	 1000 );

	result = libfvde_metadata_read_type_0x0011(
	          metadata,
	          io_handle,
	          42,
	          block_data,
	          8128,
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

	byte_stream_copy_from_uint32_little_endian(
	 &( block_data[ 184 ] ),
	 1 );

	/* Test metadata size mismatch
	 */
	byte_stream_copy_from_uint32_little_endian(
	 block_data,
	 4096 );

	result = libfvde_metadata_read_type_0x0011(
	          metadata,
	          io_handle,
	          42,
	          block_data,
	          8128,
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

	byte_stream_copy_from_uint32_little_endian(
	 block_data,
	 8192 );

	/* Test volume groups descriptor offset out of bounds
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( block_data[ 156 ] ),
	 100 );

	result = libfvde_metadata_read_type_0x0011(
	          metadata,
	          io_handle,
	          42,
	          block_data,
	          8128,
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

	byte_stream_copy_from_uint32_little_endian(
	 &( block_data[ 156 ] ),
	 320 );

	/* Test XML offset out of bounds
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( block_data[ 160 ] ),
	 100 );

	result = libfvde_metadata_read_type_0x0011(
	          metadata,
	          io_handle,
	          42,
	          block_data,
	          8128,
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
	result = libfvde_metadata_free(
	          &metadata,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "metadata",
	 metadata );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvde_io_handle_free(
	          &io_handle,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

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
	if( metadata != NULL )
	{
		libfvde_metadata_free(
		 &metadata,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libfvde_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfvde_metadata_read_volume_group_plist function
 * Returns 1 if successful or 0 if not
 */
int fvde_test_metadata_read_volume_group_plist(
     void )
{
	uint8_t non_dict_data[ 8 ] = { 'N', 'O', 'T', 'X', 'M', 'L', '!', 0 };
	uint8_t bad_xml_data[ 16 ] = "<dict><broken";

	libcerror_error_t *error     = NULL;
	libfvde_metadata_t *metadata = NULL;
	int result                   = 0;

	/* Initialize test
	 */
	result = libfvde_metadata_initialize(
	          &metadata,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "metadata",
	 metadata );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libfvde_metadata_read_volume_group_plist(
	          metadata,
	          non_dict_data,
	          8,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvde_metadata_read_volume_group_plist(
	          metadata,
	          fvde_test_metadata_volume_group_plist_data1,
	          358,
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
	result = libfvde_metadata_read_volume_group_plist(
	          NULL,
	          fvde_test_metadata_volume_group_plist_data1,
	          358,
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

	/* Test volume group name already set
	 */
	result = libfvde_metadata_read_volume_group_plist(
	          metadata,
	          fvde_test_metadata_volume_group_plist_data1,
	          358,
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

	result = libfvde_metadata_free(
	          &metadata,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvde_metadata_initialize(
	          &metadata,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvde_metadata_read_volume_group_plist(
	          metadata,
	          NULL,
	          358,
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

	result = libfvde_metadata_read_volume_group_plist(
	          metadata,
	          fvde_test_metadata_volume_group_plist_data1,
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

	result = libfvde_metadata_read_volume_group_plist(
	          metadata,
	          fvde_test_metadata_volume_group_plist_data1,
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

	result = libfvde_metadata_read_volume_group_plist(
	          metadata,
	          bad_xml_data,
	          14,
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
	result = libfvde_metadata_free(
	          &metadata,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "metadata",
	 metadata );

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
	if( metadata != NULL )
	{
		libfvde_metadata_free(
		 &metadata,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfvde_metadata_read_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int fvde_test_metadata_read_file_io_handle(
     void )
{
	uint8_t block_data[ 8192 ];

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libfvde_io_handle_t *io_handle   = NULL;
	libfvde_metadata_t *metadata     = NULL;
	void *memcpy_result              = NULL;
	void *memset_result              = NULL;
	uint32_t calculated_checksum     = 0;
	int result                       = 0;

#if defined( HAVE_FVDE_TEST_MEMORY )
	int number_of_malloc_fail_tests  = 2;
	int test_number                  = 0;
#endif

	/* Initialize test
	 */
	result = libfvde_io_handle_initialize(
	          &io_handle,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	io_handle->block_size    = 4096;
	io_handle->metadata_size = 8192;

	/* Prepare a valid 8192-byte metadata block of type 0x0011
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
	 0x0011 );

	byte_stream_copy_from_uint32_little_endian(
	 &( block_data[ 12 ] ),
	 0x12345678UL );

	byte_stream_copy_from_uint64_little_endian(
	 &( block_data[ 16 ] ),
	 (uint64_t) 1 );

	byte_stream_copy_from_uint32_little_endian(
	 &( block_data[ 48 ] ),
	 8192 );

	/* Type 0x0011 payload starts at offset 64
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( block_data[ 64 ] ),
	 8192 );

	byte_stream_copy_from_uint32_little_endian(
	 &( block_data[ 64 + 156 ] ),
	 320 );

	byte_stream_copy_from_uint32_little_endian(
	 &( block_data[ 64 + 160 ] ),
	 384 );

	byte_stream_copy_from_uint32_little_endian(
	 &( block_data[ 64 + 184 ] ),
	 0 );

	memcpy_result = memory_copy(
	                 &( block_data[ 64 + 320 ] ),
	                 fvde_test_metadata_volume_group_plist_data1,
	                358 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	result = libfvde_checksum_calculate_weak_crc32(
	          &calculated_checksum,
	          &( block_data[ 8 ] ),
	          8192 - 8,
	          0xffffffffUL,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	byte_stream_copy_from_uint32_little_endian(
	 block_data,
	 calculated_checksum );

	result = libbfio_memory_range_initialize(
	          &file_io_handle,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_set(
	          file_io_handle,
	          block_data,
	          8192,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_handle_open(
	          file_io_handle,
	          LIBBFIO_OPEN_READ,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvde_metadata_initialize(
	          &metadata,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = libfvde_metadata_read_file_io_handle(
	          metadata,
	          io_handle,
	          file_io_handle,
	          0,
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
	result = libfvde_metadata_read_file_io_handle(
	          NULL,
	          io_handle,
	          file_io_handle,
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

	result = libfvde_metadata_read_file_io_handle(
	          metadata,
	          NULL,
	          file_io_handle,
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

	io_handle->block_size = 0;

	result = libfvde_metadata_read_file_io_handle(
	          metadata,
	          io_handle,
	          file_io_handle,
	          0,
	          &error );

	io_handle->block_size = 4096;

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	io_handle->metadata_size = 4096;

	result = libfvde_metadata_read_file_io_handle(
	          metadata,
	          io_handle,
	          file_io_handle,
	          0,
	          &error );

	io_handle->metadata_size = 8192;

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfvde_metadata_read_file_io_handle(
	          metadata,
	          io_handle,
	          NULL,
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

	/* Test short read at offset past EOF
	 */
	result = libfvde_metadata_read_file_io_handle(
	          metadata,
	          io_handle,
	          file_io_handle,
	          4096,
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

	/* Test unsupported metadata block type (0x0012 with valid checksum)
	 */
	byte_stream_copy_from_uint16_little_endian(
	 &( block_data[ 10 ] ),
	 0x0012 );

	result = libfvde_checksum_calculate_weak_crc32(
	          &calculated_checksum,
	          &( block_data[ 8 ] ),
	          8192 - 8,
	          0xffffffffUL,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	byte_stream_copy_from_uint32_little_endian(
	 block_data,
	 calculated_checksum );

	result = libfvde_metadata_read_file_io_handle(
	          metadata,
	          io_handle,
	          file_io_handle,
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

	/* Test corrupted metadata block checksum
	 */
	block_data[ 0 ] ^= 0xff;

	result = libfvde_metadata_read_file_io_handle(
	          metadata,
	          io_handle,
	          file_io_handle,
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

	/* Restore valid type 0x0011 block for memory failure tests
	 */
	byte_stream_copy_from_uint16_little_endian(
	 &( block_data[ 10 ] ),
	 0x0011 );

	result = libfvde_checksum_calculate_weak_crc32(
	          &calculated_checksum,
	          &( block_data[ 8 ] ),
	          8192 - 8,
	          0xffffffffUL,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	byte_stream_copy_from_uint32_little_endian(
	 block_data,
	 calculated_checksum );

#if defined( HAVE_FVDE_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		result = libfvde_metadata_free(
		          &metadata,
		          &error );

		FVDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libfvde_metadata_initialize(
		          &metadata,
		          &error );

		FVDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		/* Test libfvde_metadata_read_file_io_handle with malloc failing
		 */
		fvde_test_malloc_attempts_before_fail = test_number;

		result = libfvde_metadata_read_file_io_handle(
		          metadata,
		          io_handle,
		          file_io_handle,
		          0,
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
#endif /* defined( HAVE_FVDE_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libfvde_metadata_free(
	          &metadata,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "metadata",
	 metadata );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_handle_close(
	          file_io_handle,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvde_io_handle_free(
	          &io_handle,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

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
	if( metadata != NULL )
	{
		libfvde_metadata_free(
		 &metadata,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libfvde_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfvde_metadata_get_utf8_volume_group_name_size and
 * libfvde_metadata_get_utf8_volume_group_name functions
 * Returns 1 if successful or 0 if not
 */
int fvde_test_metadata_get_utf8_volume_group_name(
     void )
{
	uint8_t utf8_string[ 64 ];

	libcerror_error_t *error     = NULL;
	libfvde_metadata_t *metadata = NULL;
	size_t utf8_string_size      = 0;
	int result                   = 0;

	/* Initialize test
	 */
	result = libfvde_metadata_initialize(
	          &metadata,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test unset volume group name (returns 0)
	 */
	result = libfvde_metadata_get_utf8_volume_group_name_size(
	          metadata,
	          &utf8_string_size,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvde_metadata_get_utf8_volume_group_name(
	          metadata,
	          utf8_string,
	          64,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Populate volume group name via plist
	 */
	result = libfvde_metadata_read_volume_group_plist(
	          metadata,
	          fvde_test_metadata_volume_group_plist_data1,
	          358,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = libfvde_metadata_get_utf8_volume_group_name_size(
	          metadata,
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

	result = libfvde_metadata_get_utf8_volume_group_name(
	          metadata,
	          utf8_string,
	          64,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = narrow_string_compare(
	          (char *) utf8_string,
	          "Macintosh HD",
	          12 );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libfvde_metadata_get_utf8_volume_group_name_size(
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

	result = libfvde_metadata_get_utf8_volume_group_name_size(
	          metadata,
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

	result = libfvde_metadata_get_utf8_volume_group_name(
	          NULL,
	          utf8_string,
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

	result = libfvde_metadata_get_utf8_volume_group_name(
	          metadata,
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

	result = libfvde_metadata_get_utf8_volume_group_name(
	          metadata,
	          utf8_string,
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

	/* Clean up
	 */
	result = libfvde_metadata_free(
	          &metadata,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "metadata",
	 metadata );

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
	if( metadata != NULL )
	{
		libfvde_metadata_free(
		 &metadata,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfvde_metadata_get_utf16_volume_group_name_size and
 * libfvde_metadata_get_utf16_volume_group_name functions
 * Returns 1 if successful or 0 if not
 */
int fvde_test_metadata_get_utf16_volume_group_name(
     void )
{
	uint16_t utf16_string[ 64 ];

	libcerror_error_t *error     = NULL;
	libfvde_metadata_t *metadata = NULL;
	size_t utf16_string_size     = 0;
	int result                   = 0;

	/* Initialize test
	 */
	result = libfvde_metadata_initialize(
	          &metadata,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test unset volume group name (returns 0)
	 */
	result = libfvde_metadata_get_utf16_volume_group_name_size(
	          metadata,
	          &utf16_string_size,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvde_metadata_get_utf16_volume_group_name(
	          metadata,
	          utf16_string,
	          64,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Populate volume group name via plist
	 */
	result = libfvde_metadata_read_volume_group_plist(
	          metadata,
	          fvde_test_metadata_volume_group_plist_data1,
	          358,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = libfvde_metadata_get_utf16_volume_group_name_size(
	          metadata,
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

	result = libfvde_metadata_get_utf16_volume_group_name(
	          metadata,
	          utf16_string,
	          64,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_EQUAL_UINT16(
	 "utf16_string[ 0 ]",
	 utf16_string[ 0 ],
	 (uint16_t) 'M' );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfvde_metadata_get_utf16_volume_group_name_size(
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

	result = libfvde_metadata_get_utf16_volume_group_name_size(
	          metadata,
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

	result = libfvde_metadata_get_utf16_volume_group_name(
	          NULL,
	          utf16_string,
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

	result = libfvde_metadata_get_utf16_volume_group_name(
	          metadata,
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

	result = libfvde_metadata_get_utf16_volume_group_name(
	          metadata,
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

	/* Clean up
	 */
	result = libfvde_metadata_free(
	          &metadata,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "metadata",
	 metadata );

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
	if( metadata != NULL )
	{
		libfvde_metadata_free(
		 &metadata,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfvde_metadata_get_number_of_physical_volume_descriptors and
 * libfvde_metadata_get_physical_volume_descriptor_by_index functions
 * Returns 1 if successful or 0 if not
 */
int fvde_test_metadata_get_physical_volume_descriptors(
     void )
{
	libcerror_error_t *error                                         = NULL;
	libfvde_metadata_t *metadata                                     = NULL;
	libfvde_physical_volume_descriptor_t *physical_volume_descriptor = NULL;
	int number_of_physical_volume_descriptors                        = 0;
	int result                                                       = 0;

	/* Initialize test
	 */
	result = libfvde_metadata_initialize(
	          &metadata,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvde_metadata_read_volume_group_plist(
	          metadata,
	          fvde_test_metadata_volume_group_plist_data1,
	          358,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = libfvde_metadata_get_number_of_physical_volume_descriptors(
	          metadata,
	          &number_of_physical_volume_descriptors,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "number_of_physical_volume_descriptors",
	 number_of_physical_volume_descriptors,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvde_metadata_get_physical_volume_descriptor_by_index(
	          metadata,
	          0,
	          &physical_volume_descriptor,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "physical_volume_descriptor",
	 physical_volume_descriptor );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfvde_metadata_get_number_of_physical_volume_descriptors(
	          NULL,
	          &number_of_physical_volume_descriptors,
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

	result = libfvde_metadata_get_number_of_physical_volume_descriptors(
	          metadata,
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

	result = libfvde_metadata_get_physical_volume_descriptor_by_index(
	          NULL,
	          0,
	          &physical_volume_descriptor,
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

	result = libfvde_metadata_get_physical_volume_descriptor_by_index(
	          metadata,
	          -1,
	          &physical_volume_descriptor,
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

	result = libfvde_metadata_get_physical_volume_descriptor_by_index(
	          metadata,
	          99,
	          &physical_volume_descriptor,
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

	result = libfvde_metadata_get_physical_volume_descriptor_by_index(
	          metadata,
	          0,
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
	result = libfvde_metadata_free(
	          &metadata,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "metadata",
	 metadata );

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
	if( metadata != NULL )
	{
		libfvde_metadata_free(
		 &metadata,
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
	 "libfvde_metadata_initialize",
	 fvde_test_metadata_initialize );

	FVDE_TEST_RUN(
	 "libfvde_metadata_free",
	 fvde_test_metadata_free );

	FVDE_TEST_RUN(
	 "libfvde_metadata_read_type_0x0011",
	 fvde_test_metadata_read_type_0x0011 );

	FVDE_TEST_RUN(
	 "libfvde_metadata_read_volume_group_plist",
	 fvde_test_metadata_read_volume_group_plist );

	FVDE_TEST_RUN(
	 "libfvde_metadata_read_file_io_handle",
	 fvde_test_metadata_read_file_io_handle );

	FVDE_TEST_RUN(
	 "libfvde_metadata_get_utf8_volume_group_name",
	 fvde_test_metadata_get_utf8_volume_group_name );

	FVDE_TEST_RUN(
	 "libfvde_metadata_get_utf16_volume_group_name",
	 fvde_test_metadata_get_utf16_volume_group_name );

	FVDE_TEST_RUN(
	 "libfvde_metadata_get_physical_volume_descriptors",
	 fvde_test_metadata_get_physical_volume_descriptors );

#endif /* defined( __GNUC__ ) && !defined( LIBFVDE_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFVDE_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}

