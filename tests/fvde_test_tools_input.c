/*
 * Tools input functions test program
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

#define _XOPEN_SOURCE 600

#include <common.h>
#include <file_stream.h>
#include <system_string.h>
#include <types.h>

#if defined( HAVE_FCNTL_H )
#include <fcntl.h>
#endif

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#if defined( HAVE_TERMIOS_H )
#include <termios.h>
#endif

#if defined( HAVE_UNISTD_H )
#include <unistd.h>
#endif

#include "fvde_test_libcerror.h"
#include "fvde_test_macros.h"
#include "fvde_test_unused.h"

#include "../fvdetools/fvdetools_input.h"

/* Tests the fvdetools_prompt_for_password function
 * Returns 1 if successful or 0 if not
 */
int fvde_test_tools_input_prompt_for_password(
     void )
{
	system_character_t password[ 64 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

#if !defined( WINAPI ) && !defined( __MINGW32__ ) && defined( HAVE_FCNTL_H ) && defined( HAVE_TERMIOS_H ) && defined( HAVE_UNISTD_H )
	int saved_stdin_fd       = -1;
	int slave_fd             = -1;
#endif

#if !defined( WINAPI ) && !defined( __MINGW32__ ) && !defined( __CYGWIN__ ) && defined( HAVE_FCNTL_H ) && defined( HAVE_TERMIOS_H ) && defined( HAVE_UNISTD_H )
	FILE *output_stream      = NULL;
	char *slave_name         = NULL;
	ssize_t write_count      = 0;
	int master_fd            = -1;
	struct termios slave_termios;
#endif

	/* Test error cases
	 */
	result = fvdetools_prompt_for_password(
	          stdout,
	          NULL,
	          password,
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

	result = fvdetools_prompt_for_password(
	          stdout,
	          _SYSTEM_STRING( "Password" ),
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

	result = fvdetools_prompt_for_password(
	          stdout,
	          _SYSTEM_STRING( "Password" ),
	          password,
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

	result = fvdetools_prompt_for_password(
	          stdout,
	          _SYSTEM_STRING( "Password" ),
	          password,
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

#if !defined( WINAPI ) && !defined( __MINGW32__ ) && defined( HAVE_FCNTL_H ) && defined( HAVE_TERMIOS_H ) && defined( HAVE_UNISTD_H )
	/* Test non-TTY stdin error case (tcgetattr fails)
	 */
	saved_stdin_fd = dup(
	                  STDIN_FILENO );

	if( saved_stdin_fd != -1 )
	{
		slave_fd = open(
		            "/dev/null",
		            O_RDONLY );

		if( slave_fd != -1 )
		{
			if( dup2(
			     slave_fd,
			     STDIN_FILENO ) != -1 )
			{
				result = fvdetools_prompt_for_password(
				          stdout,
				          _SYSTEM_STRING( "Password" ),
				          password,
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
			}
			close(
			 slave_fd );

			slave_fd = -1;
		}
#if !defined( __CYGWIN__ )
		/* Test regular PTY password entry with backspace and overflow
		 */
		master_fd = posix_openpt(
		             O_RDWR | O_NOCTTY );

		if( master_fd != -1 )
		{
			if( ( grantpt(
			       master_fd ) == 0 )
			 && ( unlockpt(
			       master_fd ) == 0 ) )
			{
				slave_name = ptsname(
				              master_fd );

				if( slave_name != NULL )
				{
					slave_fd = open(
					            slave_name,
					            O_RDWR | O_NOCTTY );
				}
			}
			if( slave_fd != -1 )
			{
				/* Disable echo and canonical mode before writing to the master so
				 * echoed output does not block tcsetattr( TCSADRAIN ) on FreeBSD
				 */
				result = tcgetattr(
				          slave_fd,
				          &slave_termios );

				FVDE_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 0 );

				slave_termios.c_lflag      &= ~( ECHO | ICANON );
				slave_termios.c_cc[ VMIN ]  = 1;
				slave_termios.c_cc[ VTIME ] = 0;

				result = tcsetattr(
				          slave_fd,
				          TCSANOW,
				          &slave_termios );

				FVDE_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 0 );

				output_stream = file_stream_open(
				                 _SYSTEM_STRING( "/dev/null" ),
				                 FILE_STREAM_OPEN_WRITE );

				if( ( output_stream != NULL )
				 && ( dup2(
				       slave_fd,
				       STDIN_FILENO ) != -1 ) )
				{
					clearerr(
					 stdin );

					write_count = write(
					               master_fd,
					               "ab\x08" "cd\n",
					               6 );

					FVDE_TEST_ASSERT_EQUAL_SSIZE(
					 "write_count",
					 write_count,
					 (ssize_t) 6 );

					result = fvdetools_prompt_for_password(
					          output_stream,
					          _SYSTEM_STRING( "Password" ),
					          password,
					          64,
					          &error );

					FVDE_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 1 );

					FVDE_TEST_ASSERT_IS_NULL(
					 "error",
					 error );

					result = system_string_compare(
					          password,
					          _SYSTEM_STRING( "acd" ),
					          4 );

					FVDE_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 0 );

					/* Test password buffer too small
					 */
					write_count = write(
					               master_fd,
					               "012345678901234567890123456789012\n",
					               34 );

					FVDE_TEST_ASSERT_EQUAL_SSIZE(
					 "write_count",
					 write_count,
					 (ssize_t) 34 );

					result = fvdetools_prompt_for_password(
					          output_stream,
					          _SYSTEM_STRING( "Password" ),
					          password,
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
				}
				if( output_stream != NULL )
				{
					file_stream_close(
					 output_stream );

					output_stream = NULL;
				}
				close(
				 slave_fd );

				slave_fd = -1;
			}
			close(
			 master_fd );

			master_fd = -1;
		}
#endif /* !defined( __CYGWIN__ ) */

		dup2(
		 saved_stdin_fd,
		 STDIN_FILENO );

		close(
		 saved_stdin_fd );

		saved_stdin_fd = -1;
	}
#endif /* !defined( WINAPI ) && !defined( __MINGW32__ ) && defined( HAVE_FCNTL_H ) && defined( HAVE_TERMIOS_H ) && defined( HAVE_UNISTD_H ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
#if !defined( WINAPI ) && !defined( __MINGW32__ ) && defined( HAVE_FCNTL_H ) && defined( HAVE_TERMIOS_H ) && defined( HAVE_UNISTD_H )
#if !defined( __CYGWIN__ )
	if( output_stream != NULL )
	{
		file_stream_close(
		 output_stream );
	}
#endif
	if( slave_fd != -1 )
	{
		close(
		 slave_fd );
	}
#if !defined( __CYGWIN__ )
	if( master_fd != -1 )
	{
		close(
		 master_fd );
	}
#endif
	if( saved_stdin_fd != -1 )
	{
		dup2(
		 saved_stdin_fd,
		 STDIN_FILENO );

		close(
		 saved_stdin_fd );
	}
#endif /* !defined( WINAPI ) && !defined( __MINGW32__ ) && defined( HAVE_FCNTL_H ) && defined( HAVE_TERMIOS_H ) && defined( HAVE_UNISTD_H ) */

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
	 "fvdetools_prompt_for_password",
	 fvde_test_tools_input_prompt_for_password );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
