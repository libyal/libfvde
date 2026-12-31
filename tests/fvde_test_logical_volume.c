/*
 * Library logical_volume type test program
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
#include <narrow_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#if defined( HAVE_SYS_TIME_H )
#include <sys/time.h>
#endif

#include <time.h>

#include "fvde_test_libbfio.h"
#include "fvde_test_libcdata.h"
#include "fvde_test_libcerror.h"
#include "fvde_test_libfvde.h"
#include "fvde_test_macros.h"
#include "fvde_test_memory.h"
#include "fvde_test_unused.h"

#include "../libfvde/libfvde_definitions.h"
#include "../libfvde/libfvde_encrypted_metadata.h"
#include "../libfvde/libfvde_io_handle.h"
#include "../libfvde/libfvde_logical_volume.h"
#include "../libfvde/libfvde_logical_volume_descriptor.h"
#include "../libfvde/libfvde_segment_descriptor.h"

#define FVDE_TEST_LOGICAL_VOLUME_READ_BUFFER_SIZE	4096

#if defined( __GNUC__ ) && !defined( LIBFVDE_DLL_IMPORT )

/* Tests the libfvde_logical_volume_initialize function
 * Returns 1 if successful or 0 if not
 */
int fvde_test_logical_volume_initialize(
     void )
{
	libcerror_error_t *error                                       = NULL;
	libfvde_io_handle_t *io_handle                                 = NULL;
	libfvde_logical_volume_t *logical_volume                       = NULL;
	libfvde_logical_volume_descriptor_t *logical_volume_descriptor = NULL;
	int result                                                     = 0;

#if defined( HAVE_FVDE_TEST_MEMORY )
	int number_of_malloc_fail_tests                                = 1;
	int number_of_memset_fail_tests                                = 1;
	int test_number                                                = 0;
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

	/* Test regular cases
	 */
	result = libfvde_logical_volume_initialize(
	          &logical_volume,
	          io_handle,
	          NULL,
	          logical_volume_descriptor,
	          NULL,
	          NULL,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "logical_volume",
	 logical_volume );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvde_logical_volume_free(
	          &logical_volume,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "logical_volume",
	 logical_volume );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfvde_logical_volume_initialize(
	          NULL,
	          io_handle,
	          NULL,
	          logical_volume_descriptor,
	          NULL,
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

	logical_volume = (libfvde_logical_volume_t *) 0x12345678UL;

	result = libfvde_logical_volume_initialize(
	          &logical_volume,
	          io_handle,
	          NULL,
	          logical_volume_descriptor,
	          NULL,
	          NULL,
	          &error );

	logical_volume = NULL;

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfvde_logical_volume_initialize(
	          &logical_volume,
	          NULL,
	          NULL,
	          logical_volume_descriptor,
	          NULL,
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

	result = libfvde_logical_volume_initialize(
	          &logical_volume,
	          io_handle,
	          NULL,
	          NULL,
	          NULL,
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

#if defined( HAVE_FVDE_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libfvde_logical_volume_initialize with malloc failing
		 */
		fvde_test_malloc_attempts_before_fail = test_number;

		result = libfvde_logical_volume_initialize(
		          &logical_volume,
		          io_handle,
		          NULL,
		          logical_volume_descriptor,
		          NULL,
		          NULL,
		          &error );

		if( fvde_test_malloc_attempts_before_fail != -1 )
		{
			fvde_test_malloc_attempts_before_fail = -1;

			if( logical_volume != NULL )
			{
				libfvde_logical_volume_free(
				 &logical_volume,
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
			 "logical_volume",
			 logical_volume );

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
		/* Test libfvde_logical_volume_initialize with memset failing
		 */
		fvde_test_memset_attempts_before_fail = test_number;

		result = libfvde_logical_volume_initialize(
		          &logical_volume,
		          io_handle,
		          NULL,
		          logical_volume_descriptor,
		          NULL,
		          NULL,
		          &error );

		if( fvde_test_memset_attempts_before_fail != -1 )
		{
			fvde_test_memset_attempts_before_fail = -1;

			if( logical_volume != NULL )
			{
				libfvde_logical_volume_free(
				 &logical_volume,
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
			 "logical_volume",
			 logical_volume );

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
	if( logical_volume != NULL )
	{
		libfvde_logical_volume_free(
		 &logical_volume,
		 NULL );
	}
	if( logical_volume_descriptor != NULL )
	{
		libfvde_logical_volume_descriptor_free(
		 &logical_volume_descriptor,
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

#endif /* defined( __GNUC__ ) && !defined( LIBFVDE_DLL_IMPORT ) */

/* Tests the libfvde_logical_volume_free function
 * Returns 1 if successful or 0 if not
 */
int fvde_test_logical_volume_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfvde_logical_volume_free(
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

#if defined( __GNUC__ ) && !defined( LIBFVDE_DLL_IMPORT )

/* Tests the libfvde_internal_logical_volume_read_buffer_from_file_io_pool function
 * Returns 1 if successful or 0 if not
 */
int fvde_test_internal_logical_volume_read_buffer_from_file_io_pool(
     libfvde_logical_volume_t *logical_volume )
{
	uint8_t buffer[ FVDE_TEST_LOGICAL_VOLUME_READ_BUFFER_SIZE ];

	libcerror_error_t *error = NULL;
	time_t timestamp         = 0;
	size64_t remaining_size  = 0;
	size64_t size            = 0;
	size_t read_size         = 0;
	ssize_t read_count       = 0;
	off64_t offset           = 0;
	off64_t read_offset      = 0;
	int number_of_tests      = 1024;
	int random_number        = 0;
	int result               = 0;
	int test_number          = 0;

	/* Determine size
	 */
	result = libfvde_logical_volume_get_size(
	          logical_volume,
	          &size,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Reset offset to 0
	 */
	offset = libfvde_logical_volume_seek_offset(
	          logical_volume,
	          0,
	          SEEK_SET,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	read_size = FVDE_TEST_LOGICAL_VOLUME_READ_BUFFER_SIZE;

	if( size < FVDE_TEST_LOGICAL_VOLUME_READ_BUFFER_SIZE )
	{
		read_size = (size_t) size;
	}
	read_count = libfvde_internal_logical_volume_read_buffer_from_file_io_pool(
	              (libfvde_internal_logical_volume_t *) logical_volume,
	              ( (libfvde_internal_logical_volume_t *) logical_volume )->file_io_pool,
	              buffer,
	              FVDE_TEST_LOGICAL_VOLUME_READ_BUFFER_SIZE,
	              &error );

	FVDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) read_size );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( size > 8 )
	{
		/* Set offset to size - 8
		 */
		offset = libfvde_logical_volume_seek_offset(
		          logical_volume,
		          -8,
		          SEEK_END,
		          &error );

		FVDE_TEST_ASSERT_EQUAL_INT64(
		 "offset",
		 offset,
		 (int64_t) size - 8 );

		FVDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Read buffer on size boundary
		 */
		read_count = libfvde_internal_logical_volume_read_buffer_from_file_io_pool(
		              (libfvde_internal_logical_volume_t *) logical_volume,
		              ( (libfvde_internal_logical_volume_t *) logical_volume )->file_io_pool,
		              buffer,
		              FVDE_TEST_LOGICAL_VOLUME_READ_BUFFER_SIZE,
		              &error );

		FVDE_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 8 );

		FVDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Read buffer beyond size boundary
		 */
		read_count = libfvde_internal_logical_volume_read_buffer_from_file_io_pool(
		              (libfvde_internal_logical_volume_t *) logical_volume,
		              ( (libfvde_internal_logical_volume_t *) logical_volume )->file_io_pool,
		              buffer,
		              FVDE_TEST_LOGICAL_VOLUME_READ_BUFFER_SIZE,
		              &error );

		FVDE_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 0 );

		FVDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Stress test read buffer
	 */
	timestamp = time(
	             NULL );

	srand(
	 (unsigned int) timestamp );

	offset = libfvde_logical_volume_seek_offset(
	          logical_volume,
	          0,
	          SEEK_SET,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	remaining_size = size;

	for( test_number = 0;
	     test_number < number_of_tests;
	     test_number++ )
	{
		random_number = rand();

		FVDE_TEST_ASSERT_GREATER_THAN_INT(
		 "random_number",
		 random_number,
		 -1 );

		read_size = (size_t) random_number % FVDE_TEST_LOGICAL_VOLUME_READ_BUFFER_SIZE;

#if defined( FVDE_TEST_VOLUME_VERBOSE )
		fprintf(
		 stdout,
		 "libfvde_logical_volume_read_buffer: at offset: %" PRIi64 " (0x%08" PRIx64 ") of size: %" PRIzd "\n",
		 read_offset,
		 read_offset,
		 read_size );
#endif
		read_count = libfvde_internal_logical_volume_read_buffer_from_file_io_pool(
		              (libfvde_internal_logical_volume_t *) logical_volume,
		              ( (libfvde_internal_logical_volume_t *) logical_volume )->file_io_pool,
		              buffer,
		              read_size,
		              &error );

		if( read_size > remaining_size )
		{
			read_size = (size_t) remaining_size;
		}
		FVDE_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) read_size );

		FVDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		read_offset += read_count;

		result = libfvde_logical_volume_get_offset(
		          logical_volume,
		          &offset,
		          &error );

		FVDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FVDE_TEST_ASSERT_EQUAL_INT64(
		 "offset",
		 offset,
		 read_offset );

		FVDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		remaining_size -= read_count;

		if( remaining_size == 0 )
		{
			offset = libfvde_logical_volume_seek_offset(
			          logical_volume,
			          0,
			          SEEK_SET,
			          &error );

			FVDE_TEST_ASSERT_EQUAL_INT64(
			 "offset",
			 offset,
			 (int64_t) 0 );

			FVDE_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			read_offset = 0;

			remaining_size = size;
		}
	}
	/* Reset offset to 0
	 */
	offset = libfvde_logical_volume_seek_offset(
	          logical_volume,
	          0,
	          SEEK_SET,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	read_count = libfvde_internal_logical_volume_read_buffer_from_file_io_pool(
	              NULL,
	              ( (libfvde_internal_logical_volume_t *) logical_volume )->file_io_pool,
	              buffer,
	              FVDE_TEST_LOGICAL_VOLUME_READ_BUFFER_SIZE,
	              &error );

	FVDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libfvde_internal_logical_volume_read_buffer_from_file_io_pool(
	              (libfvde_internal_logical_volume_t *) logical_volume,
	              ( (libfvde_internal_logical_volume_t *) logical_volume )->file_io_pool,
	              NULL,
	              FVDE_TEST_LOGICAL_VOLUME_READ_BUFFER_SIZE,
	              &error );

	FVDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libfvde_internal_logical_volume_read_buffer_from_file_io_pool(
	              (libfvde_internal_logical_volume_t *) logical_volume,
	              ( (libfvde_internal_logical_volume_t *) logical_volume )->file_io_pool,
	              buffer,
	              (size_t) SSIZE_MAX + 1,
	              &error );

	FVDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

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

/* Tests the libfvde_internal_logical_volume_open_read_volume_header_data function
 * Returns 1 if successful or 0 if not
 */
int fvde_test_internal_logical_volume_open_read_volume_header_data(
     void )
{
	uint8_t header_data[ 512 ];

	libcerror_error_t *error                                       = NULL;
	libfvde_io_handle_t *io_handle                                 = NULL;
	libfvde_logical_volume_descriptor_t *logical_volume_descriptor = NULL;
	libfvde_logical_volume_t *logical_volume                       = NULL;
	void *memset_result                                            = NULL;
	int result                                                     = 0;

	/* Initialize test
	 */
	result = libfvde_io_handle_initialize(
	          &io_handle,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvde_logical_volume_descriptor_initialize(
	          &logical_volume_descriptor,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvde_logical_volume_initialize(
	          &logical_volume,
	          io_handle,
	          NULL,
	          logical_volume_descriptor,
	          NULL,
	          NULL,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test HFS+ ("H+") signature
	 */
	memset_result = memory_set(
	                 header_data,
	                 0,
	                 512 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	header_data[ 0 ] = (uint8_t) 'H';
	header_data[ 1 ] = (uint8_t) '+';

	result = libfvde_internal_logical_volume_open_read_volume_header_data(
	          (libfvde_internal_logical_volume_t *) logical_volume,
	          header_data,
	          512,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test HFSX ("HX") signature
	 */
	header_data[ 1 ] = (uint8_t) 'X';

	result = libfvde_internal_logical_volume_open_read_volume_header_data(
	          (libfvde_internal_logical_volume_t *) logical_volume,
	          header_data,
	          512,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test unrecognized signature (returns 0)
	 */
	header_data[ 0 ] = 0;
	header_data[ 1 ] = 0;

	result = libfvde_internal_logical_volume_open_read_volume_header_data(
	          (libfvde_internal_logical_volume_t *) logical_volume,
	          header_data,
	          512,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfvde_internal_logical_volume_open_read_volume_header_data(
	          NULL,
	          header_data,
	          512,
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

	result = libfvde_internal_logical_volume_open_read_volume_header_data(
	          (libfvde_internal_logical_volume_t *) logical_volume,
	          NULL,
	          512,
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

	result = libfvde_internal_logical_volume_open_read_volume_header_data(
	          (libfvde_internal_logical_volume_t *) logical_volume,
	          header_data,
	          100,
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

	result = libfvde_internal_logical_volume_open_read_volume_header_data(
	          (libfvde_internal_logical_volume_t *) logical_volume,
	          header_data,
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

	/* Clean up
	 */
	result = libfvde_logical_volume_free(
	          &logical_volume,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvde_logical_volume_descriptor_free(
	          &logical_volume_descriptor,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( logical_volume != NULL )
	{
		libfvde_logical_volume_free(
		 &logical_volume,
		 NULL );
	}
	if( logical_volume_descriptor != NULL )
	{
		libfvde_logical_volume_descriptor_free(
		 &logical_volume_descriptor,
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

/* Tests unencrypted logical volume open, read, seek, and metadata getters
 * Returns 1 if successful or 0 if not
 */
int fvde_test_logical_volume_unencrypted_operations(
     void )
{
	uint8_t expected_uuid[ 16 ] = {
		0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88,
		0x99, 0xaa, 0xbb, 0xcc, 0xdd, 0xee, 0xff, 0x00 };
	uint16_t utf16_string[ 64 ];
	uint8_t read_buffer[ 64 ];
	uint8_t utf8_string[ 64 ];
	uint8_t uuid_data[ 16 ];
	uint8_t volume_data[ 8192 ];

	libbfio_handle_t *file_io_handle                               = NULL;
	libbfio_pool_t *file_io_pool                                   = NULL;
	libcerror_error_t *error                                       = NULL;
	libfvde_io_handle_t *io_handle                                 = NULL;
	libfvde_logical_volume_descriptor_t *logical_volume_descriptor = NULL;
	libfvde_logical_volume_t *logical_volume                       = NULL;
	libfvde_segment_descriptor_t *segment_descriptor               = NULL;
	void *memcpy_result                                            = NULL;
	void *memset_result                                            = NULL;
	size64_t size                                                  = 0;
	size_t utf16_string_size                                       = 0;
	size_t utf8_string_size                                        = 0;
	ssize_t read_count                                             = 0;
	off64_t offset                                                 = 0;
	int entry_index                                                = 0;
	int result                                                     = 0;

	/* Initialize test
	 */
	result = libfvde_io_handle_initialize(
	          &io_handle,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle->block_size       = 4096;
	io_handle->bytes_per_sector = 512;

	result = libfvde_logical_volume_descriptor_initialize(
	          &logical_volume_descriptor,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memcpy_result = memory_copy(
	                 logical_volume_descriptor->identifier,
	                 expected_uuid,
	                 16 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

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
	logical_volume_descriptor->size      = 12288;

	/* Segment 0 at logical block 0 (physical block 0, 1 block = 4096 bytes)
	 */
	result = libfvde_segment_descriptor_initialize(
	          &segment_descriptor,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	segment_descriptor->physical_volume_index = 0;
	segment_descriptor->physical_block_number = 0;
	segment_descriptor->logical_block_number  = 0;
	segment_descriptor->number_of_blocks      = 1;

	result = libcdata_array_append_entry(
	          logical_volume_descriptor->segment_descriptors,
	          &entry_index,
	          (intptr_t *) segment_descriptor,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	segment_descriptor = NULL;

	/* Segment 1 at logical block 2 (leaves a sparse gap at logical block 1
	 * and a trailing sparse segment after block 2 up to 16384 bytes)
	 */
	logical_volume_descriptor->size = 16384;

	result = libfvde_segment_descriptor_initialize(
	          &segment_descriptor,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	segment_descriptor->physical_volume_index = 0;
	segment_descriptor->physical_block_number = 1;
	segment_descriptor->logical_block_number  = 2;
	segment_descriptor->number_of_blocks      = 1;

	result = libcdata_array_append_entry(
	          logical_volume_descriptor->segment_descriptors,
	          &entry_index,
	          (intptr_t *) segment_descriptor,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	segment_descriptor = NULL;

	/* Prepare synthetic HFS+ volume data
	 */
	memset_result = memory_set(
	                 volume_data,
	                 0,
	                 8192 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	volume_data[ 1024 ] = (uint8_t) 'H';
	volume_data[ 1025 ] = (uint8_t) '+';
	volume_data[ 4096 ] = 0xde;
	volume_data[ 4097 ] = 0xad;

	result = libbfio_memory_range_initialize(
	          &file_io_handle,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_set(
	          file_io_handle,
	          volume_data,
	          8192,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_pool_initialize(
	          &file_io_pool,
	          1,
	          LIBBFIO_POOL_UNLIMITED_NUMBER_OF_OPEN_HANDLES,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_pool_set_handle(
	          file_io_pool,
	          0,
	          file_io_handle,
	          LIBBFIO_OPEN_READ,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	file_io_handle = NULL;

	result = libfvde_logical_volume_initialize(
	          &logical_volume,
	          io_handle,
	          file_io_pool,
	          logical_volume_descriptor,
	          NULL,
	          NULL,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test open_read
	 */
	result = libfvde_internal_logical_volume_open_read(
	          (libfvde_internal_logical_volume_t *) logical_volume,
	          file_io_pool,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test is_locked (should be 0 for unencrypted HFS+)
	 */
	result = libfvde_logical_volume_is_locked(
	          logical_volume,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test unlock on already-unlocked volume (returns 1)
	 */
	result = libfvde_logical_volume_unlock(
	          logical_volume,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test get_size
	 */
	result = libfvde_logical_volume_get_size(
	          logical_volume,
	          &size,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 size,
	 (size64_t) 16384 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test get_identifier
	 */
	result = libfvde_logical_volume_get_identifier(
	          logical_volume,
	          uuid_data,
	          16,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = memory_compare(
	          uuid_data,
	          expected_uuid,
	          16 );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test get_utf8_name_size / get_utf8_name
	 */
	result = libfvde_logical_volume_get_utf8_name_size(
	          logical_volume,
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

	result = libfvde_logical_volume_get_utf8_name(
	          logical_volume,
	          utf8_string,
	          64,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = narrow_string_compare(
	          (char *) utf8_string,
	          "Macintosh HD",
	          12 );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test get_utf16_name_size / get_utf16_name
	 */
	result = libfvde_logical_volume_get_utf16_name_size(
	          logical_volume,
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

	result = libfvde_logical_volume_get_utf16_name(
	          logical_volume,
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

	/* Test read_buffer_at_offset at HFS+ header, sparse block, and second data block
	 */
	read_count = libfvde_logical_volume_read_buffer_at_offset(
	              logical_volume,
	              read_buffer,
	              16,
	              1024,
	              &error );

	FVDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 16 );

	FVDE_TEST_ASSERT_EQUAL_UINT8(
	 "read_buffer[ 0 ]",
	 read_buffer[ 0 ],
	 (uint8_t) 'H' );

	FVDE_TEST_ASSERT_EQUAL_UINT8(
	 "read_buffer[ 1 ]",
	 read_buffer[ 1 ],
	 (uint8_t) '+' );

	/* Read from sparse gap (logical offset 4096)
	 */
	read_count = libfvde_logical_volume_read_buffer_at_offset(
	              logical_volume,
	              read_buffer,
	              16,
	              4096,
	              &error );

	FVDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 16 );

	FVDE_TEST_ASSERT_EQUAL_UINT8(
	 "read_buffer[ 0 ]",
	 read_buffer[ 0 ],
	 (uint8_t) 0 );

	/* Read from second segment (logical offset 8192 -> physical block 1 -> offset 4096)
	 */
	read_count = libfvde_logical_volume_read_buffer_at_offset(
	              logical_volume,
	              read_buffer,
	              16,
	              8192,
	              &error );

	FVDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 16 );

	FVDE_TEST_ASSERT_EQUAL_UINT8(
	 "read_buffer[ 0 ]",
	 read_buffer[ 0 ],
	 (uint8_t) 0xde );

	FVDE_TEST_ASSERT_EQUAL_UINT8(
	 "read_buffer[ 1 ]",
	 read_buffer[ 1 ],
	 (uint8_t) 0xad );

	/* Test seek_offset (SEEK_CUR, SEEK_SET, SEEK_END) and read_buffer
	 */
	offset = libfvde_logical_volume_seek_offset(
	          logical_volume,
	          -16,
	          SEEK_CUR,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 8192 );

	read_count = libfvde_logical_volume_read_buffer(
	              logical_volume,
	              read_buffer,
	              16,
	              &error );

	FVDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 16 );

	/* Run the built-in stress test helper
	 */
	result = fvde_test_internal_logical_volume_read_buffer_from_file_io_pool(
	          logical_volume );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test public API error cases
	 */
	result = libfvde_logical_volume_is_locked(
	          NULL,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfvde_logical_volume_unlock(
	          NULL,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfvde_logical_volume_get_size(
	          NULL,
	          &size,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfvde_logical_volume_get_size(
	          logical_volume,
	          NULL,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfvde_logical_volume_get_offset(
	          NULL,
	          &offset,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfvde_logical_volume_get_offset(
	          logical_volume,
	          NULL,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfvde_logical_volume_get_identifier(
	          NULL,
	          uuid_data,
	          16,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfvde_logical_volume_get_identifier(
	          logical_volume,
	          NULL,
	          16,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfvde_logical_volume_get_utf8_name_size(
	          NULL,
	          &utf8_string_size,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfvde_logical_volume_get_utf8_name_size(
	          logical_volume,
	          NULL,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfvde_logical_volume_get_utf8_name(
	          NULL,
	          utf8_string,
	          64,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfvde_logical_volume_get_utf8_name(
	          logical_volume,
	          NULL,
	          64,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfvde_logical_volume_get_utf16_name_size(
	          NULL,
	          &utf16_string_size,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfvde_logical_volume_get_utf16_name_size(
	          logical_volume,
	          NULL,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfvde_logical_volume_get_utf16_name(
	          NULL,
	          utf16_string,
	          64,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfvde_logical_volume_get_utf16_name(
	          logical_volume,
	          NULL,
	          64,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	read_count = libfvde_logical_volume_read_buffer(
	              NULL,
	              read_buffer,
	              16,
	              &error );

	FVDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	read_count = libfvde_logical_volume_read_buffer(
	              logical_volume,
	              NULL,
	              16,
	              &error );

	FVDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	read_count = libfvde_logical_volume_read_buffer_at_offset(
	              NULL,
	              read_buffer,
	              16,
	              0,
	              &error );

	FVDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	read_count = libfvde_logical_volume_read_buffer_at_offset(
	              logical_volume,
	              read_buffer,
	              16,
	              -1,
	              &error );

	FVDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	read_count = libfvde_logical_volume_read_buffer_at_offset(
	              logical_volume,
	              NULL,
	              16,
	              0,
	              &error );

	FVDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	offset = libfvde_logical_volume_seek_offset(
	          NULL,
	          0,
	          SEEK_SET,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	libcerror_error_free(
	 &error );

	offset = libfvde_logical_volume_seek_offset(
	          logical_volume,
	          -1,
	          SEEK_SET,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	libcerror_error_free(
	 &error );

	offset = libfvde_logical_volume_seek_offset(
	          logical_volume,
	          0,
	          -1,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	libcerror_error_free(
	 &error );

	/* Test open_read error when already open
	 */
	result = libfvde_internal_logical_volume_open_read(
	          (libfvde_internal_logical_volume_t *) logical_volume,
	          file_io_pool,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test internal NULL argument errors
	 */
	result = libfvde_internal_logical_volume_open_read(
	          NULL,
	          file_io_pool,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfvde_internal_logical_volume_close(
	          NULL,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfvde_internal_logical_volume_unlock(
	          NULL,
	          file_io_pool,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfvde_internal_logical_volume_open_read_keys(
	          NULL,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfvde_internal_logical_volume_open_read_volume_header(
	          NULL,
	          file_io_pool,
	          0,
	          1024,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	offset = libfvde_internal_logical_volume_seek_offset(
	          NULL,
	          0,
	          SEEK_SET,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libfvde_logical_volume_free(
	          &logical_volume,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_pool_free(
	          &file_io_pool,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvde_logical_volume_descriptor_free(
	          &logical_volume_descriptor,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( logical_volume != NULL )
	{
		libfvde_logical_volume_free(
		 &logical_volume,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( file_io_pool != NULL )
	{
		libbfio_pool_free(
		 &file_io_pool,
		 NULL );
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
	if( io_handle != NULL )
	{
		libfvde_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests encrypted logical volume unlock, key/password setters, and decryption
 * Returns 1 if successful or 0 if not
 */
int fvde_test_logical_volume_encrypted_and_keys(
     void )
{
	uint8_t volume_master_key[ 16 ] = {
		0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
		0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f };
	uint8_t family_identifier[ 16 ] = {
		0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17,
		0x18, 0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0x1f };
	/* AES-128-XTS encryption of block 0 ("H+" + 14 zero bytes) of sector 2
	 * using key = volume_master_key and tweak_key = SHA-256( key || family_id )[0..15]
	 */
	uint8_t encrypted_header_block[ 16 ] = {
		0x42, 0x57, 0xfe, 0x56, 0xcf, 0xb9, 0x71, 0x2a,
		0xee, 0x09, 0xf5, 0x29, 0x10, 0x9d, 0xe3, 0x79 };
	uint16_t utf16_password[ 8 ]    = { 's', 'e', 'c', 'r', 'e', 't', '1', 0 };
	uint16_t utf16_password2[ 8 ]   = { 's', 'e', 'c', 'r', 'e', 't', '2', 0 };
	uint8_t read_buffer[ 16 ];
	uint8_t volume_data[ 4096 ];

	libbfio_handle_t *file_io_handle                               = NULL;
	libbfio_pool_t *file_io_pool                                   = NULL;
	libcerror_error_t *error                                       = NULL;
	libfvde_encrypted_metadata_t *encrypted_metadata               = NULL;
	libfvde_io_handle_t *io_handle                                 = NULL;
	libfvde_logical_volume_descriptor_t *logical_volume_descriptor = NULL;
	libfvde_logical_volume_t *logical_volume                       = NULL;
	libfvde_segment_descriptor_t *segment_descriptor               = NULL;
	void *memcpy_result                                            = NULL;
	void *memset_result                                            = NULL;
	ssize_t read_count                                             = 0;
	off64_t offset                                                 = 0;
	int entry_index                                                = 0;
	int result                                                     = 0;

	/* Initialize test
	 */
	result = libfvde_io_handle_initialize(
	          &io_handle,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle->block_size       = 4096;
	io_handle->bytes_per_sector = 512;

	result = libfvde_encrypted_metadata_initialize(
	          &encrypted_metadata,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvde_logical_volume_descriptor_initialize(
	          &logical_volume_descriptor,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memcpy_result = memory_copy(
	                 logical_volume_descriptor->family_identifier,
	                 family_identifier,
	                 16 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	logical_volume_descriptor->size = 4096;

	result = libfvde_segment_descriptor_initialize(
	          &segment_descriptor,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	segment_descriptor->physical_volume_index = 0;
	segment_descriptor->physical_block_number = 0;
	segment_descriptor->logical_block_number  = 0;
	segment_descriptor->number_of_blocks      = 1;

	result = libcdata_array_append_entry(
	          logical_volume_descriptor->segment_descriptors,
	          &entry_index,
	          (intptr_t *) segment_descriptor,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	segment_descriptor = NULL;

	/* Prepare sector 2 (offset 1024) containing AES-128-XTS encrypted HFS+ header ("H+")
	 */
	memset_result = memory_set(
	                 volume_data,
	                 0,
	                 4096 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	memcpy_result = memory_copy(
	                 &( volume_data[ 1024 ] ),
	                 encrypted_header_block,
	                 16 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	result = libbfio_memory_range_initialize(
	          &file_io_handle,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_set(
	          file_io_handle,
	          volume_data,
	          4096,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_pool_initialize(
	          &file_io_pool,
	          1,
	          LIBBFIO_POOL_UNLIMITED_NUMBER_OF_OPEN_HANDLES,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_pool_set_handle(
	          file_io_pool,
	          0,
	          file_io_handle,
	          LIBBFIO_OPEN_READ,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	file_io_handle = NULL;

	/* Case 1: open locked, verify locked behavior, then set_key and unlock
	 */
	result = libfvde_logical_volume_initialize(
	          &logical_volume,
	          io_handle,
	          file_io_pool,
	          logical_volume_descriptor,
	          encrypted_metadata,
	          NULL,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvde_internal_logical_volume_open_read(
	          (libfvde_internal_logical_volume_t *) logical_volume,
	          file_io_pool,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvde_logical_volume_is_locked(
	          logical_volume,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test reading and seeking while locked fail
	 */
	read_count = libfvde_logical_volume_read_buffer(
	              logical_volume,
	              read_buffer,
	              16,
	              &error );

	FVDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	offset = libfvde_logical_volume_seek_offset(
	          logical_volume,
	          0,
	          SEEK_SET,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	libcerror_error_free(
	 &error );

	/* Test password and recovery password setters (set twice to test clearing previous value)
	 */
	result = libfvde_logical_volume_set_utf8_password(
	          logical_volume,
	          (uint8_t *) "password1",
	          9,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvde_logical_volume_set_utf8_password(
	          logical_volume,
	          (uint8_t *) "password2",
	          9,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvde_logical_volume_set_utf16_password(
	          logical_volume,
	          utf16_password,
	          7,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvde_logical_volume_set_utf16_password(
	          logical_volume,
	          utf16_password2,
	          7,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvde_logical_volume_set_utf8_recovery_password(
	          logical_volume,
	          (uint8_t *) "AAAA-BBBB-CCCC-DDDD-EEEE-FFFF",
	          29,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvde_logical_volume_set_utf8_recovery_password(
	          logical_volume,
	          (uint8_t *) "1111-2222-3333-4444-5555-6666",
	          29,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvde_logical_volume_set_utf16_recovery_password(
	          logical_volume,
	          utf16_password,
	          7,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvde_logical_volume_set_utf16_recovery_password(
	          logical_volume,
	          utf16_password2,
	          7,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test key and password setter error cases
	 */
	result = libfvde_logical_volume_set_key(
	          NULL,
	          volume_master_key,
	          16,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfvde_logical_volume_set_key(
	          logical_volume,
	          NULL,
	          16,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfvde_logical_volume_set_key(
	          logical_volume,
	          volume_master_key,
	          8,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfvde_logical_volume_set_utf8_password(
	          NULL,
	          (uint8_t *) "password1",
	          9,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfvde_logical_volume_set_utf8_password(
	          logical_volume,
	          NULL,
	          9,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfvde_logical_volume_set_utf16_password(
	          NULL,
	          utf16_password,
	          7,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfvde_logical_volume_set_utf16_password(
	          logical_volume,
	          NULL,
	          7,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfvde_logical_volume_set_utf8_recovery_password(
	          NULL,
	          (uint8_t *) "recovery",
	          8,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfvde_logical_volume_set_utf8_recovery_password(
	          logical_volume,
	          NULL,
	          8,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfvde_logical_volume_set_utf16_recovery_password(
	          NULL,
	          utf16_password,
	          7,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfvde_logical_volume_set_utf16_recovery_password(
	          logical_volume,
	          NULL,
	          7,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Set volume master key and unlock
	 */
	result = libfvde_logical_volume_set_key(
	          logical_volume,
	          volume_master_key,
	          16,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvde_logical_volume_unlock(
	          logical_volume,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvde_logical_volume_is_locked(
	          logical_volume,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfvde_logical_volume_free(
	          &logical_volume,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Case 2: set_key before open_read so segments are marked encrypted and
	 * read_buffer_at_offset decrypts the sector
	 */
	result = libfvde_logical_volume_initialize(
	          &logical_volume,
	          io_handle,
	          file_io_pool,
	          logical_volume_descriptor,
	          encrypted_metadata,
	          NULL,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvde_logical_volume_set_key(
	          logical_volume,
	          volume_master_key,
	          16,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvde_internal_logical_volume_open_read(
	          (libfvde_internal_logical_volume_t *) logical_volume,
	          file_io_pool,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvde_logical_volume_is_locked(
	          logical_volume,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	read_count = libfvde_logical_volume_read_buffer_at_offset(
	              logical_volume,
	              read_buffer,
	              16,
	              1024,
	              &error );

	FVDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 16 );

	FVDE_TEST_ASSERT_EQUAL_UINT8(
	 "read_buffer[ 0 ]",
	 read_buffer[ 0 ],
	 (uint8_t) 'H' );

	FVDE_TEST_ASSERT_EQUAL_UINT8(
	 "read_buffer[ 1 ]",
	 read_buffer[ 1 ],
	 (uint8_t) '+' );

	/* Test libfvde_internal_logical_volume_close on open logical volume
	 */
	result = libfvde_internal_logical_volume_close(
	          (libfvde_internal_logical_volume_t *) logical_volume,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = libfvde_logical_volume_free(
	          &logical_volume,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_pool_free(
	          &file_io_pool,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvde_logical_volume_descriptor_free(
	          &logical_volume_descriptor,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvde_encrypted_metadata_free(
	          &encrypted_metadata,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( logical_volume != NULL )
	{
		libfvde_logical_volume_free(
		 &logical_volume,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( file_io_pool != NULL )
	{
		libbfio_pool_free(
		 &file_io_pool,
		 NULL );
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
	if( encrypted_metadata != NULL )
	{
		libfvde_encrypted_metadata_free(
		 &encrypted_metadata,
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

/* Tests internal logical volume error cases and key reading branches
 * Returns 1 if successful or 0 if not
 */
int fvde_test_logical_volume_internal_error_cases(
     void )
{
	uint8_t volume_master_key[ 16 ] = {
		0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
		0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f };

	libbfio_pool_t *file_io_pool                                   = NULL;
	libcerror_error_t *error                                       = NULL;
	libfvde_encrypted_metadata_t *encrypted_metadata               = NULL;
	libfvde_encryption_context_plist_t *encrypted_root_plist       = NULL;
	libfvde_internal_logical_volume_t *internal_logical_volume     = NULL;
	libfvde_io_handle_t *io_handle                                 = NULL;
	libfvde_keyring_t *saved_keyring                               = NULL;
	libfvde_logical_volume_descriptor_t *logical_volume_descriptor = NULL;
	libfvde_logical_volume_t *logical_volume                       = NULL;
	int result                                                     = 0;

#if defined( HAVE_FVDE_TEST_MEMORY )
	int test_number                                                = 0;
#endif

	/* Test NULL argument error cases
	 */
	result = libfvde_internal_logical_volume_close(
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

	result = libfvde_internal_logical_volume_open_read(
	          NULL,
	          file_io_pool,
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

	result = libfvde_internal_logical_volume_open_read_keys(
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

	result = libfvde_internal_logical_volume_open_read_volume_header(
	          NULL,
	          file_io_pool,
	          0,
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

	result = libfvde_internal_logical_volume_unlock(
	          NULL,
	          file_io_pool,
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

	/* Initialize minimal logical volume for missing-member error tests
	 */
	result = libfvde_io_handle_initialize(
	          &io_handle,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle->block_size = 4096;

	result = libfvde_logical_volume_descriptor_initialize(
	          &logical_volume_descriptor,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvde_encrypted_metadata_initialize(
	          &encrypted_metadata,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvde_encryption_context_plist_initialize(
	          &encrypted_root_plist,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_pool_initialize(
	          &file_io_pool,
	          1,
	          0,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvde_logical_volume_initialize(
	          &logical_volume,
	          io_handle,
	          file_io_pool,
	          logical_volume_descriptor,
	          encrypted_metadata,
	          encrypted_root_plist,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	internal_logical_volume = (libfvde_internal_logical_volume_t *) logical_volume;

	/* Test missing volume_data_handle in open_read_keys and open_read_volume_header
	 */
	result = libfvde_internal_logical_volume_open_read_keys(
	          internal_logical_volume,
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

	result = libfvde_internal_logical_volume_open_read_volume_header(
	          internal_logical_volume,
	          file_io_pool,
	          0,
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

	/* Test missing descriptor/encrypted_metadata/keyring in open_read_keys
	 */
	internal_logical_volume->logical_volume_descriptor = NULL;

	result = libfvde_internal_logical_volume_open_read_keys(
	          internal_logical_volume,
	          &error );

	internal_logical_volume->logical_volume_descriptor = logical_volume_descriptor;

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	internal_logical_volume->encrypted_metadata = NULL;

	result = libfvde_internal_logical_volume_open_read_keys(
	          internal_logical_volume,
	          &error );

	internal_logical_volume->encrypted_metadata = encrypted_metadata;

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	saved_keyring                    = internal_logical_volume->keyring;
	internal_logical_volume->keyring = NULL;

	result = libfvde_internal_logical_volume_open_read_keys(
	          internal_logical_volume,
	          &error );

	internal_logical_volume->keyring = saved_keyring;
	saved_keyring                    = NULL;

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test missing members in open_read
	 */
	internal_logical_volume->io_handle = NULL;

	result = libfvde_internal_logical_volume_open_read(
	          internal_logical_volume,
	          file_io_pool,
	          &error );

	internal_logical_volume->io_handle = io_handle;

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	internal_logical_volume->logical_volume_descriptor = NULL;

	result = libfvde_internal_logical_volume_open_read(
	          internal_logical_volume,
	          file_io_pool,
	          &error );

	internal_logical_volume->logical_volume_descriptor = logical_volume_descriptor;

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	internal_logical_volume->encrypted_metadata = NULL;

	result = libfvde_internal_logical_volume_open_read(
	          internal_logical_volume,
	          file_io_pool,
	          &error );

	internal_logical_volume->encrypted_metadata = encrypted_metadata;

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test open_read_keys with encrypted_root_plist set and empty plist
	 */
	result = libfvde_volume_data_handle_initialize(
	          &( internal_logical_volume->volume_data_handle ),
	          io_handle,
	          0,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvde_internal_logical_volume_open_read_keys(
	          internal_logical_volume,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open_read_keys with encrypted_metadata->encryption_context_plist_file_is_set
	 */
	encrypted_metadata->encryption_context_plist_file_is_set = 1;

	result = libfvde_internal_logical_volume_open_read_keys(
	          internal_logical_volume,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvde_logical_volume_set_utf8_password(
	          logical_volume,
	          (uint8_t *) "password",
	          8,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvde_internal_logical_volume_open_read_keys(
	          internal_logical_volume,
	          &error );

	encrypted_metadata->encryption_context_plist_file_is_set = 0;

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfvde_internal_logical_volume_open_read_keys(
	          internal_logical_volume,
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

	/* Test open_read when volume_data_handle is already set
	 */
	result = libfvde_internal_logical_volume_open_read(
	          internal_logical_volume,
	          file_io_pool,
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

	/* Test open_read_keys with volume_master_key set and memory fault injection
	 */
	result = libfvde_logical_volume_set_key(
	          logical_volume,
	          volume_master_key,
	          16,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_FVDE_TEST_MEMORY )

	for( test_number = 0;
	     test_number < 2;
	     test_number++ )
	{
		fvde_test_memcpy_attempts_before_fail = test_number;

		result = libfvde_internal_logical_volume_open_read_keys(
		          internal_logical_volume,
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
	fvde_test_malloc_attempts_before_fail = 0;

	result = libfvde_internal_logical_volume_open_read_keys(
	          internal_logical_volume,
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
#endif /* defined( HAVE_FVDE_TEST_MEMORY ) */

	/* Test open_read_volume_header with invalid offset
	 */
	result = libfvde_internal_logical_volume_open_read_volume_header(
	          internal_logical_volume,
	          file_io_pool,
	          0,
	          -1,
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
	result = libfvde_logical_volume_free(
	          &logical_volume,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_pool_free(
	          &file_io_pool,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvde_encryption_context_plist_free(
	          &encrypted_root_plist,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvde_encrypted_metadata_free(
	          &encrypted_metadata,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvde_logical_volume_descriptor_free(
	          &logical_volume_descriptor,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( saved_keyring != NULL )
	{
		internal_logical_volume->keyring = saved_keyring;
	}
	if( logical_volume != NULL )
	{
		libfvde_logical_volume_free(
		 &logical_volume,
		 NULL );
	}
	if( file_io_pool != NULL )
	{
		libbfio_pool_free(
		 &file_io_pool,
		 NULL );
	}
	if( encrypted_root_plist != NULL )
	{
		libfvde_encryption_context_plist_free(
		 &encrypted_root_plist,
		 NULL );
	}
	if( encrypted_metadata != NULL )
	{
		libfvde_encrypted_metadata_free(
		 &encrypted_metadata,
		 NULL );
	}
	if( logical_volume_descriptor != NULL )
	{
		libfvde_logical_volume_descriptor_free(
		 &logical_volume_descriptor,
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
	 "libfvde_logical_volume_initialize",
	 fvde_test_logical_volume_initialize );

#endif /* defined( __GNUC__ ) && !defined( LIBFVDE_DLL_IMPORT ) */

	FVDE_TEST_RUN(
	 "libfvde_logical_volume_free",
	 fvde_test_logical_volume_free );

#if defined( __GNUC__ ) && !defined( LIBFVDE_DLL_IMPORT )

	FVDE_TEST_RUN(
	 "libfvde_internal_logical_volume_open_read_volume_header_data",
	 fvde_test_internal_logical_volume_open_read_volume_header_data );

	FVDE_TEST_RUN(
	 "libfvde_logical_volume_unencrypted_operations",
	 fvde_test_logical_volume_unencrypted_operations );

	FVDE_TEST_RUN(
	 "libfvde_logical_volume_encrypted_and_keys",
	 fvde_test_logical_volume_encrypted_and_keys );

	FVDE_TEST_RUN(
	 "libfvde_logical_volume_internal_error_cases",
	 fvde_test_logical_volume_internal_error_cases );

#endif /* defined( __GNUC__ ) && !defined( LIBFVDE_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

