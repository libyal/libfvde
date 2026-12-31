/*
 * Tools mount_file_entry type test program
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
#include <memory.h>
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>
#include <wide_string.h>

#if defined( HAVE_SYS_STAT_H )
#include <sys/stat.h>
#endif

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fvde_test_getopt.h"
#include "fvde_test_libcerror.h"
#include "fvde_test_libfvde.h"
#include "fvde_test_macros.h"
#include "fvde_test_memory.h"
#include "fvde_test_unused.h"

#include "../fvdetools/mount_file_entry.h"
#include "../fvdetools/mount_file_system.h"
#include "../fvdetools/mount_handle.h"

#if !defined( S_IFDIR )
#define S_IFDIR 0x4000
#endif

#if !defined( S_IFREG )
#define S_IFREG 0x8000
#endif

/* Tests the mount_file_entry_initialize function
 * Returns 1 if successful or 0 if not
 */
int fvde_test_tools_mount_file_entry_initialize(
     void )
{
	libcerror_error_t *error         = NULL;
	mount_file_entry_t *file_entry   = NULL;
	mount_file_system_t *file_system = NULL;
	int result                       = 0;

#if defined( HAVE_FVDE_TEST_MEMORY )
	int number_of_malloc_fail_tests  = 2;
	int number_of_memset_fail_tests  = 1;
	int test_number                  = 0;
#endif

	/* Test error cases
	 */
	result = mount_file_entry_initialize(
	          NULL,
	          NULL,
	          -1,
	          _SYSTEM_STRING( "fvde1" ),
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

	file_entry = (mount_file_entry_t *) 0x12345678UL;

	result = mount_file_entry_initialize(
	          &file_entry,
	          NULL,
	          -1,
	          _SYSTEM_STRING( "fvde1" ),
	          &error );

	file_entry = NULL;

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_initialize(
	          &file_entry,
	          NULL,
	          -1,
	          _SYSTEM_STRING( "fvde1" ),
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

	/* Test regular cases
	 */
	result = mount_file_system_initialize(
	          &file_system,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_entry_initialize(
	          &file_entry,
	          file_system,
	          0,
	          _SYSTEM_STRING( "fvde1" ),
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry",
	 file_entry );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "file_entry",
	 file_entry );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular case without name
	 */
	result = mount_file_entry_initialize(
	          &file_entry,
	          file_system,
	          -1,
	          NULL,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry",
	 file_entry );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_FVDE_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test mount_file_entry_initialize with malloc failing
		 */
		fvde_test_malloc_attempts_before_fail = test_number;

		result = mount_file_entry_initialize(
		          &file_entry,
		          file_system,
		          0,
		          _SYSTEM_STRING( "fvde1" ),
		          &error );

		if( fvde_test_malloc_attempts_before_fail != -1 )
		{
			fvde_test_malloc_attempts_before_fail = -1;

			if( file_entry != NULL )
			{
				mount_file_entry_free(
				 &file_entry,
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
			 "file_entry",
			 file_entry );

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
		/* Test mount_file_entry_initialize with memset failing
		 */
		fvde_test_memset_attempts_before_fail = test_number;

		result = mount_file_entry_initialize(
		          &file_entry,
		          file_system,
		          0,
		          _SYSTEM_STRING( "fvde1" ),
		          &error );

		if( fvde_test_memset_attempts_before_fail != -1 )
		{
			fvde_test_memset_attempts_before_fail = -1;

			if( file_entry != NULL )
			{
				mount_file_entry_free(
				 &file_entry,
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
			 "file_entry",
			 file_entry );

			FVDE_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
	/* Test mount_file_entry_initialize with memcpy failing
	 */
	fvde_test_memcpy_attempts_before_fail = 0;

	result = mount_file_entry_initialize(
	          &file_entry,
	          file_system,
	          0,
	          _SYSTEM_STRING( "fvde1" ),
	          &error );

	if( fvde_test_memcpy_attempts_before_fail != -1 )
	{
		fvde_test_memcpy_attempts_before_fail = -1;

		if( file_entry != NULL )
		{
			mount_file_entry_free(
			 &file_entry,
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
		 "file_entry",
		 file_entry );

		FVDE_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_FVDE_TEST_MEMORY ) */

	result = mount_file_system_free(
	          &file_system,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	if( file_entry != NULL )
	{
		mount_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( file_system != NULL )
	{
		mount_file_system_free(
		 &file_system,
		 NULL );
	}
	return( 0 );
}

/* Tests the mount_file_entry_free function
 * Returns 1 if successful or 0 if not
 */
int fvde_test_tools_mount_file_entry_free(
     void )
{
	libcerror_error_t *error       = NULL;
	mount_file_entry_t *file_entry = NULL;
	int result                     = 0;

	/* Test error cases
	 */
	result = mount_file_entry_free(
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

	/* Test regular case with NULL pointer
	 */
	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	return( 0 );
}

/* Tests the mount_file_entry getter functions
 * Returns 1 if successful or 0 if not
 */
int fvde_test_tools_mount_file_entry_getters(
     void )
{
	system_character_t name[ 32 ];

	libcerror_error_t *error         = NULL;
	mount_file_entry_t *file_entry   = NULL;
	mount_file_entry_t *parent_entry = NULL;
	mount_file_entry_t *sub_entry    = NULL;
	mount_file_system_t *file_system = NULL;
	size64_t size                    = 0;
	size_t name_size                 = 0;
	ssize_t read_count               = 0;
	uint64_t timestamp               = 0;
	uint16_t file_mode               = 0;
	int number_of_sub_entries        = 0;
	int result                       = 0;

	/* Test error cases with NULL file_entry
	 */
	result = mount_file_entry_get_parent_file_entry(
	          NULL,
	          &parent_entry,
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

	result = mount_file_entry_get_creation_time(
	          NULL,
	          &timestamp,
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

	result = mount_file_entry_get_access_time(
	          NULL,
	          &timestamp,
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

	result = mount_file_entry_get_modification_time(
	          NULL,
	          &timestamp,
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

	result = mount_file_entry_get_inode_change_time(
	          NULL,
	          &timestamp,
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

	result = mount_file_entry_get_file_mode(
	          NULL,
	          &file_mode,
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

	result = mount_file_entry_get_name_size(
	          NULL,
	          &name_size,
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

	result = mount_file_entry_get_name(
	          NULL,
	          name,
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

	result = mount_file_entry_get_number_of_sub_file_entries(
	          NULL,
	          &number_of_sub_entries,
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

	result = mount_file_entry_get_sub_file_entry_by_index(
	          NULL,
	          0,
	          &sub_entry,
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

	read_count = mount_file_entry_read_buffer_at_offset(
	              NULL,
	              name,
	              16,
	              0,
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

	result = mount_file_entry_get_size(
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

	/* Initialize file system with path prefix and 1 logical volume entry
	 */
	result = mount_file_system_initialize(
	          &file_system,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_system_set_path_prefix(
	          file_system,
	          _SYSTEM_STRING( "/fvde" ),
	          6,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_system_append_logical_volume(
	          file_system,
	          NULL,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test root file entry (logical_volume_index == -1, name == NULL)
	 */
	result = mount_file_entry_initialize(
	          &file_entry,
	          file_system,
	          -1,
	          NULL,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Parent of root returns 0
	 */
	result = mount_file_entry_get_parent_file_entry(
	          file_entry,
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

	parent_entry = (mount_file_entry_t *) 0x12345678UL;

	result = mount_file_entry_get_parent_file_entry(
	          file_entry,
	          &parent_entry,
	          &error );

	parent_entry = NULL;

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_parent_file_entry(
	          file_entry,
	          &parent_entry,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "parent_entry",
	 parent_entry );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Timestamps error & regular cases
	 */
	result = mount_file_entry_get_creation_time(
	          file_entry,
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

	result = mount_file_entry_get_creation_time(
	          file_entry,
	          &timestamp,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_entry_get_access_time(
	          file_entry,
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

	result = mount_file_entry_get_access_time(
	          file_entry,
	          &timestamp,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_entry_get_modification_time(
	          file_entry,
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

	result = mount_file_entry_get_modification_time(
	          file_entry,
	          &timestamp,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_entry_get_inode_change_time(
	          file_entry,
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

	result = mount_file_entry_get_inode_change_time(
	          file_entry,
	          &timestamp,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* File mode
	 */
	result = mount_file_entry_get_file_mode(
	          file_entry,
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

	result = mount_file_entry_get_file_mode(
	          file_entry,
	          &file_mode,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_EQUAL_UINT16(
	 "file_mode",
	 file_mode,
	 (uint16_t) ( S_IFDIR | 0555 ) );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Name missing on root
	 */
	result = mount_file_entry_get_name_size(
	          file_entry,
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

	result = mount_file_entry_get_name_size(
	          file_entry,
	          &name_size,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_EQUAL_SIZE(
	 "name_size",
	 name_size,
	 (size_t) 0 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_entry_get_name(
	          file_entry,
	          name,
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

	/* Size on root entry
	 */
	result = mount_file_entry_get_size(
	          file_entry,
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

	result = mount_file_entry_get_size(
	          file_entry,
	          &size,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 size,
	 (uint64_t) 0 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Sub file entries
	 */
	result = mount_file_entry_get_number_of_sub_file_entries(
	          file_entry,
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

	result = mount_file_entry_get_number_of_sub_file_entries(
	          file_entry,
	          &number_of_sub_entries,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "number_of_sub_entries",
	 number_of_sub_entries,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_entry_get_sub_file_entry_by_index(
	          file_entry,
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

	sub_entry = (mount_file_entry_t *) 0x12345678UL;

	result = mount_file_entry_get_sub_file_entry_by_index(
	          file_entry,
	          0,
	          &sub_entry,
	          &error );

	sub_entry = NULL;

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_sub_file_entry_by_index(
	          file_entry,
	          -1,
	          &sub_entry,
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

	result = mount_file_entry_get_sub_file_entry_by_index(
	          file_entry,
	          1,
	          &sub_entry,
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

	result = mount_file_entry_get_sub_file_entry_by_index(
	          file_entry,
	          0,
	          &sub_entry,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "sub_entry",
	 sub_entry );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test properties of sub_entry (logical_volume_index == 0)
	 */
	result = mount_file_entry_get_file_mode(
	          sub_entry,
	          &file_mode,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_EQUAL_UINT16(
	 "file_mode",
	 file_mode,
	 (uint16_t) ( S_IFREG | 0444 ) );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_entry_get_name_size(
	          sub_entry,
	          &name_size,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_EQUAL_SIZE(
	 "name_size",
	 name_size,
	 (size_t) 6 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_entry_get_name(
	          sub_entry,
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

	result = mount_file_entry_get_name(
	          sub_entry,
	          name,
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

	result = mount_file_entry_get_name(
	          sub_entry,
	          name,
	          2,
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

	result = mount_file_entry_get_name(
	          sub_entry,
	          name,
	          32,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = system_string_compare(
	          name,
	          _SYSTEM_STRING( "fvde1" ),
	          6 );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_file_entry_get_parent_file_entry(
	          sub_entry,
	          &parent_entry,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "parent_entry",
	 parent_entry );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_entry_free(
	          &parent_entry,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Read/size error on sub_entry with NULL logical volume
	 */
	read_count = mount_file_entry_read_buffer_at_offset(
	              file_entry,
	              name,
	              16,
	              0,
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

	read_count = mount_file_entry_read_buffer_at_offset(
	              sub_entry,
	              name,
	              16,
	              0,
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

	result = mount_file_entry_get_size(
	          sub_entry,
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

	result = mount_file_entry_free(
	          &sub_entry,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_system_free(
	          &file_system,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	if( parent_entry != NULL )
	{
		mount_file_entry_free(
		 &parent_entry,
		 NULL );
	}
	if( sub_entry != NULL )
	{
		mount_file_entry_free(
		 &sub_entry,
		 NULL );
	}
	if( file_entry != NULL )
	{
		mount_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( file_system != NULL )
	{
		mount_file_system_free(
		 &file_system,
		 NULL );
	}
	return( 0 );
}

/* Tests the mount_file_entry functions with an opened volume
 * Returns 1 if successful or 0 if not
 */
int fvde_test_tools_mount_file_entry_with_source(
     system_character_t *source )
{
	uint8_t buffer[ 64 ];

	libcerror_error_t *error       = NULL;
	mount_file_entry_t *file_entry = NULL;
	mount_handle_t *mount_handle   = NULL;
	size64_t size                  = 0;
	ssize_t read_count             = 0;
	int result                     = 0;

	result = mount_handle_initialize(
	          &mount_handle,
	          1,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_handle_set_path_prefix(
	          mount_handle,
	          _SYSTEM_STRING( "/fvde" ),
	          6,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_handle_open(
	          mount_handle,
	          &source,
	          1,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          _SYSTEM_STRING( "/fvde1" ),
	          &file_entry,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry",
	 file_entry );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_entry_get_size(
	          file_entry,
	          &size,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = mount_file_entry_read_buffer_at_offset(
	              file_entry,
	              buffer,
	              64,
	              0,
	              &error );

	if( read_count == -1 )
	{
		FVDE_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	else
	{
		FVDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_handle_close(
	          mount_handle,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_handle_free(
	          &mount_handle,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	if( file_entry != NULL )
	{
		mount_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( mount_handle != NULL )
	{
		mount_handle_free(
		 &mount_handle,
		 NULL );
	}
	return( 0 );
}

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc,
     wchar_t * const argv[] )
#else
int main(
     int argc,
     char * const argv[] )
#endif
{
	system_character_t *source = NULL;
	system_integer_t option    = 0;

	while( ( option = fvde_test_getopt(
	                   argc,
	                   argv,
	                   _SYSTEM_STRING( "e:k:o:p:r:u" ) ) ) != (system_integer_t) -1 )
	{
		switch( option )
		{
			case (system_integer_t) '?':
			default:
				fprintf(
				 stderr,
				 "Invalid argument: %" PRIs_SYSTEM ".\n",
				 argv[ optind - 1 ] );

				return( EXIT_FAILURE );

			case (system_integer_t) 'e':
			case (system_integer_t) 'k':
			case (system_integer_t) 'o':
			case (system_integer_t) 'p':
			case (system_integer_t) 'r':
			case (system_integer_t) 'u':
				break;
		}
	}
	if( optind < argc )
	{
		source = argv[ optind ];
	}
	FVDE_TEST_RUN(
	 "mount_file_entry_initialize",
	 fvde_test_tools_mount_file_entry_initialize );

	FVDE_TEST_RUN(
	 "mount_file_entry_free",
	 fvde_test_tools_mount_file_entry_free );

	FVDE_TEST_RUN(
	 "mount_file_entry_getters",
	 fvde_test_tools_mount_file_entry_getters );

	if( source != NULL )
	{
		FVDE_TEST_RUN_WITH_ARGS(
		 "mount_file_entry_with_source",
		 fvde_test_tools_mount_file_entry_with_source,
		 source );
	}
	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
