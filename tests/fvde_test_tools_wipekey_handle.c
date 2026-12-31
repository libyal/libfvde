/*
 * Tools wipekey_handle type test program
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
#include <system_string.h>
#include <types.h>
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fvde_test_libcaes.h"
#include "fvde_test_libcerror.h"
#include "fvde_test_macros.h"
#include "fvde_test_memory.h"
#include "fvde_test_unused.h"

#include "../fvdetools/wipekey_handle.h"

uint8_t fvde_test_tools_wipekey_handle_key[ 16 ] = {
	0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
	0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f };

uint8_t fvde_test_tools_wipekey_handle_tweak_key[ 16 ] = {
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

uint8_t fvde_test_tools_wipekey_handle_tweak_value[ 16 ] = {
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

const char *fvde_test_tools_wipekey_handle_xml_plist = \
	"<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
	"<plist version=\"1.0\">\n"
	"<dict>\n"
	"<key>CryptoUsers</key>\n"
	"<array/>\n"
	"</dict>\n"
	"</plist>\n";

/* Tests the wipekey_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int fvde_test_tools_wipekey_handle_initialize(
     void )
{
	libcerror_error_t *error         = NULL;
	wipekey_handle_t *wipekey_handle = NULL;
	int result                       = 0;

#if defined( HAVE_FVDE_TEST_MEMORY )
	int number_of_malloc_fail_tests  = 2;
	int number_of_memset_fail_tests  = 1;
	int test_number                  = 0;
#endif

	/* Test regular cases
	 */
	result = wipekey_handle_initialize(
	          &wipekey_handle,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "wipekey_handle",
	 wipekey_handle );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = wipekey_handle_free(
	          &wipekey_handle,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "wipekey_handle",
	 wipekey_handle );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = wipekey_handle_initialize(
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

	wipekey_handle = (wipekey_handle_t *) 0x12345678UL;

	result = wipekey_handle_initialize(
	          &wipekey_handle,
	          &error );

	wipekey_handle = NULL;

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
		/* Test wipekey_handle_initialize with malloc failing
		 */
		fvde_test_malloc_attempts_before_fail = test_number;

		result = wipekey_handle_initialize(
		          &wipekey_handle,
		          &error );

		if( fvde_test_malloc_attempts_before_fail != -1 )
		{
			fvde_test_malloc_attempts_before_fail = -1;

			if( wipekey_handle != NULL )
			{
				wipekey_handle_free(
				 &wipekey_handle,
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
			 "wipekey_handle",
			 wipekey_handle );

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
		/* Test wipekey_handle_initialize with memset failing
		 */
		fvde_test_memset_attempts_before_fail = test_number;

		result = wipekey_handle_initialize(
		          &wipekey_handle,
		          &error );

		if( fvde_test_memset_attempts_before_fail != -1 )
		{
			fvde_test_memset_attempts_before_fail = -1;

			if( wipekey_handle != NULL )
			{
				wipekey_handle_free(
				 &wipekey_handle,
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
			 "wipekey_handle",
			 wipekey_handle );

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
	if( wipekey_handle != NULL )
	{
		wipekey_handle_free(
		 &wipekey_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the wipekey_handle_free function
 * Returns 1 if successful or 0 if not
 */
int fvde_test_tools_wipekey_handle_free(
     void )
{
	libcerror_error_t *error         = NULL;
	wipekey_handle_t *wipekey_handle = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = wipekey_handle_free(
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
	result = wipekey_handle_free(
	          &wipekey_handle,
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

/* Tests the wipekey_handle_signal_abort function
 * Returns 1 if successful or 0 if not
 */
int fvde_test_tools_wipekey_handle_signal_abort(
     void )
{
	libcerror_error_t *error         = NULL;
	wipekey_handle_t *wipekey_handle = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = wipekey_handle_signal_abort(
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

	/* Test regular case
	 */
	result = wipekey_handle_initialize(
	          &wipekey_handle,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = wipekey_handle_signal_abort(
	          wipekey_handle,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = wipekey_handle_free(
	          &wipekey_handle,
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
	if( wipekey_handle != NULL )
	{
		wipekey_handle_free(
		 &wipekey_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the wipekey_handle_set_volume_key_data function
 * Returns 1 if successful or 0 if not
 */
int fvde_test_tools_wipekey_handle_set_volume_key_data(
     void )
{
	libcerror_error_t *error         = NULL;
	wipekey_handle_t *wipekey_handle = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = wipekey_handle_set_volume_key_data(
	          NULL,
	          _SYSTEM_STRING( "000102030405060708090a0b0c0d0e0f" ),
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

	result = wipekey_handle_initialize(
	          &wipekey_handle,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test unsupported length
	 */
	result = wipekey_handle_set_volume_key_data(
	          wipekey_handle,
	          _SYSTEM_STRING( "000102" ),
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

	/* Test invalid hex characters
	 */
	result = wipekey_handle_set_volume_key_data(
	          wipekey_handle,
	          _SYSTEM_STRING( "zzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzz" ),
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

	/* Test wipekey_handle_set_volume_key_data with memset failing
	 */
	fvde_test_memset_attempts_before_fail = 0;

	result = wipekey_handle_set_volume_key_data(
	          wipekey_handle,
	          _SYSTEM_STRING( "000102030405060708090a0b0c0d0e0f" ),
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
#endif /* defined( HAVE_FVDE_TEST_MEMORY ) */

	/* Test regular case
	 */
	result = wipekey_handle_set_volume_key_data(
	          wipekey_handle,
	          _SYSTEM_STRING( "000102030405060708090a0b0c0d0e0f" ),
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          wipekey_handle->volume_key_data,
	          fvde_test_tools_wipekey_handle_key,
	          16 );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = wipekey_handle_free(
	          &wipekey_handle,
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
	if( wipekey_handle != NULL )
	{
		wipekey_handle_free(
		 &wipekey_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the wipekey_handle_open_input, wipekey_handle_wipekey_fprint
 * and wipekey_handle_close_input functions
 * Returns 1 if successful or 0 if not
 */
int fvde_test_tools_wipekey_handle_open_and_fprint(
     void )
{
	uint8_t encrypted_data[ 160 ];
	uint8_t plaintext_data[ 160 ];

	FILE *file_stream                       = NULL;
	FILE *notify_stream                     = NULL;
	libcaes_tweaked_context_t *caes_context = NULL;
	libcerror_error_t *error                = NULL;
	void *memcpy_result                     = NULL;
	void *memset_result                     = NULL;
	wipekey_handle_t *wipekey_handle        = NULL;
	size_t write_count                      = 0;
	size_t xml_length                       = 0;
	int result                              = 0;

	/* Test error cases with NULL handle
	 */
	result = wipekey_handle_open_input(
	          NULL,
	          _SYSTEM_STRING( "fvde_test_tools_wipekey_nonexistent" ),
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

	result = wipekey_handle_close_input(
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

	result = wipekey_handle_wipekey_fprint(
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

	/* Prepare encrypted plist file
	 */
	memset_result = memory_set(
	                 plaintext_data,
	                 ' ',
	                 160 );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	xml_length = narrow_string_length(
	              fvde_test_tools_wipekey_handle_xml_plist );

	memcpy_result = memory_copy(
	                 plaintext_data,
	                 fvde_test_tools_wipekey_handle_xml_plist,
	                 xml_length );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	result = libcaes_tweaked_context_initialize(
	          &caes_context,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcaes_tweaked_context_set_keys(
	          caes_context,
	          LIBCAES_CRYPT_MODE_ENCRYPT,
	          fvde_test_tools_wipekey_handle_key,
	          128,
	          fvde_test_tools_wipekey_handle_tweak_key,
	          128,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcaes_crypt_xts(
	          caes_context,
	          LIBCAES_CRYPT_MODE_ENCRYPT,
	          fvde_test_tools_wipekey_handle_tweak_value,
	          16,
	          plaintext_data,
	          160,
	          encrypted_data,
	          160,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcaes_tweaked_context_free(
	          &caes_context,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	file_stream = file_stream_open(
	               "fvde_test_tools_wipekey_handle.plist",
	               FILE_STREAM_BINARY_OPEN_WRITE );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	write_count = file_stream_write(
	               file_stream,
	               encrypted_data,
	               160 );

	FVDE_TEST_ASSERT_EQUAL_SIZE(
	 "write_count",
	 write_count,
	 (size_t) 160 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Initialize handle and redirect notify_stream
	 */
	result = wipekey_handle_initialize(
	          &wipekey_handle,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	notify_stream = file_stream_open(
	                 "fvde_test_tools_wipekey_handle.log",
	                 FILE_STREAM_OPEN_WRITE );

	FVDE_TEST_ASSERT_IS_NOT_NULL(
	 "notify_stream",
	 notify_stream );

	wipekey_handle->notify_stream = notify_stream;

	/* Test wipekey_fprint without opened plist
	 */
	result = wipekey_handle_wipekey_fprint(
	          wipekey_handle,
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

	/* Test opening non-existent file
	 */
	result = wipekey_handle_open_input(
	          wipekey_handle,
	          _SYSTEM_STRING( "fvde_test_tools_wipekey_nonexistent" ),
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

	/* Test closing without opened plist
	 */
	result = wipekey_handle_close_input(
	          wipekey_handle,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test opening with wrong key (returns 0)
	 */
	result = wipekey_handle_set_volume_key_data(
	          wipekey_handle,
	          _SYSTEM_STRING( "11111111111111111111111111111111" ),
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = wipekey_handle_open_input(
	          wipekey_handle,
	          _SYSTEM_STRING( "fvde_test_tools_wipekey_handle.plist" ),
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = wipekey_handle_close_input(
	          wipekey_handle,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test opening with valid key (returns 1) and printing
	 */
	result = wipekey_handle_set_volume_key_data(
	          wipekey_handle,
	          _SYSTEM_STRING( "000102030405060708090a0b0c0d0e0f" ),
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = wipekey_handle_open_input(
	          wipekey_handle,
	          _SYSTEM_STRING( "fvde_test_tools_wipekey_handle.plist" ),
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = wipekey_handle_wipekey_fprint(
	          wipekey_handle,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_FVDE_TEST_MEMORY )

	/* Test wipekey_handle_wipekey_fprint with malloc failing
	 */
	fvde_test_malloc_attempts_before_fail = 0;

	result = wipekey_handle_wipekey_fprint(
	          wipekey_handle,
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

	/* Test freeing handle while encrypted_root_plist is still set
	 */
	result = wipekey_handle_free(
	          &wipekey_handle,
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = file_stream_close(
	          notify_stream );

	notify_stream = NULL;

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( caes_context != NULL )
	{
		libcaes_tweaked_context_free(
		 &caes_context,
		 NULL );
	}
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	if( notify_stream != NULL )
	{
		file_stream_close(
		 notify_stream );
	}
	if( wipekey_handle != NULL )
	{
		wipekey_handle_free(
		 &wipekey_handle,
		 NULL );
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
	 "wipekey_handle_initialize",
	 fvde_test_tools_wipekey_handle_initialize );

	FVDE_TEST_RUN(
	 "wipekey_handle_free",
	 fvde_test_tools_wipekey_handle_free );

	FVDE_TEST_RUN(
	 "wipekey_handle_signal_abort",
	 fvde_test_tools_wipekey_handle_signal_abort );

	FVDE_TEST_RUN(
	 "wipekey_handle_set_volume_key_data",
	 fvde_test_tools_wipekey_handle_set_volume_key_data );

	FVDE_TEST_RUN(
	 "wipekey_handle_open_and_fprint",
	 fvde_test_tools_wipekey_handle_open_and_fprint );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
