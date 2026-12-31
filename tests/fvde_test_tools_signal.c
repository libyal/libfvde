/*
 * Tools signal functions test program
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
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fvde_test_function_hooks.h"
#include "fvde_test_libcerror.h"
#include "fvde_test_macros.h"
#include "fvde_test_unused.h"

#include "../fvdetools/fvdetools_signal.h"

void fvde_test_tools_signal_handler_function(
      fvdetools_signal_t signal FVDE_TEST_ATTRIBUTE_UNUSED )
{
	FVDE_TEST_UNREFERENCED_PARAMETER( signal )
}

#if defined( WINAPI )

/* Tests the fvdetools_signal_handler function
 * Returns 1 if successful or 0 if not
 */
int fvde_test_tools_signal_handler(
     void )
{
	BOOL result = 0;

	/* Test regular cases
	 */
	result = fvdetools_signal_handler(
	          CTRL_C_EVENT );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 (int) TRUE );

	result = fvdetools_signal_handler(
	          CTRL_LOGOFF_EVENT );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 (int) FALSE );

	return( 1 );

on_error:
	return( 0 );
}

#endif /* defined( WINAPI ) */

/* Tests the fvdetools_signal_attach function
 * Returns 1 if successful or 0 if not
 */
int fvde_test_tools_signal_attach(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = fvdetools_signal_attach(
	          fvde_test_tools_signal_handler_function,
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
	result = fvdetools_signal_attach(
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

#if !defined( WINAPI ) && defined( FVDE_TEST_FUNCTION_HOOKS )
	/* Test error cases with the signal function failing
	 */
	fvde_test_signal_attempts_before_fail = 0;

	result = fvdetools_signal_attach(
	          fvde_test_tools_signal_handler_function,
	          &error );

	if( fvde_test_signal_attempts_before_fail != -1 )
	{
		fvde_test_signal_attempts_before_fail = -1;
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
#endif /* !defined( WINAPI ) && defined( FVDE_TEST_FUNCTION_HOOKS ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the fvdetools_signal_detach function
 * Returns 1 if successful or 0 if not
 */
int fvde_test_tools_signal_detach(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = fvdetools_signal_detach(
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if !defined( WINAPI ) && defined( FVDE_TEST_FUNCTION_HOOKS )
	/* Test error cases with the signal function failing
	 */
	fvde_test_signal_attempts_before_fail = 0;

	result = fvdetools_signal_detach(
	          &error );

	if( fvde_test_signal_attempts_before_fail != -1 )
	{
		fvde_test_signal_attempts_before_fail = -1;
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
	/* Restore the default signal handler
	 */
	result = fvdetools_signal_detach(
	          &error );

	FVDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );
#endif /* !defined( WINAPI ) && defined( FVDE_TEST_FUNCTION_HOOKS ) */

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

#if defined( WINAPI )

	FVDE_TEST_RUN(
	 "fvdetools_signal_handler",
	 fvde_test_tools_signal_handler );

#endif /* defined( WINAPI ) */

	FVDE_TEST_RUN(
	 "fvdetools_signal_attach",
	 fvde_test_tools_signal_attach );

	FVDE_TEST_RUN(
	 "fvdetools_signal_detach",
	 fvde_test_tools_signal_detach );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
