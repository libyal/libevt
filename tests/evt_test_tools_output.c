/*
 * Tools output functions test program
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

#include <stdio.h>

#if defined( HAVE_IO_H ) || defined( WINAPI )
#include <io.h>
#endif

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "evt_test_libcerror.h"
#include "evt_test_macros.h"
#include "evt_test_unused.h"

#include "../evttools/evttools_output.h"

/* Tests the evttools_output_initialize function
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_output_initialize(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	result = evttools_output_initialize(
	          _IONBF,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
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

/* Tests the evttools_output_copyright_fprint function
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_output_copyright_fprint(
      void )
{
	FILE *stream = NULL;

	/* Test invocation of function only
	 */
	stream = tmpfile();

	evttools_output_copyright_fprint(
	 NULL );

	evttools_output_copyright_fprint(
	 stream );

	if( stream != NULL )
	{
		fclose(
		 stream );
	}
	return( 1 );
}

/* Tests the evttools_output_version_fprint function
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_output_version_fprint(
      void )
{
	FILE *stream = NULL;

	/* Test invocation of function only
	 */
	stream = tmpfile();

	evttools_output_version_fprint(
	 NULL,
	 "evttest" );

	evttools_output_version_fprint(
	 stream,
	 NULL );

	evttools_output_version_fprint(
	 stream,
	 "evttest" );

	if( stream != NULL )
	{
		fclose(
		 stream );
	}
	return( 1 );
}

/* Tests the evttools_output_version_detailed_fprint function
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_output_version_detailed_fprint(
      void )
{
	FILE *stream = NULL;

	/* Test invocation of function only
	 */
	stream = tmpfile();

	evttools_output_version_detailed_fprint(
	 NULL,
	 "evttest" );

	evttools_output_version_detailed_fprint(
	 stream,
	 NULL );

	evttools_output_version_detailed_fprint(
	 stream,
	 "evttest" );

	if( stream != NULL )
	{
		fclose(
		 stream );
	}
	return( 1 );
}

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc EVT_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] EVT_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc EVT_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] EVT_TEST_ATTRIBUTE_UNUSED )
#endif
{
	EVT_TEST_UNREFERENCED_PARAMETER( argc )
	EVT_TEST_UNREFERENCED_PARAMETER( argv )

	EVT_TEST_RUN(
	 "evttools_output_initialize",
	 evt_test_tools_output_initialize );

	EVT_TEST_RUN(
	 "evttools_output_copyright_fprint",
	 evt_test_tools_output_copyright_fprint );

	EVT_TEST_RUN(
	 "evttools_output_version_fprint",
	 evt_test_tools_output_version_fprint );

	EVT_TEST_RUN(
	 "evttools_output_version_detailed_fprint",
	 evt_test_tools_output_version_detailed_fprint );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

