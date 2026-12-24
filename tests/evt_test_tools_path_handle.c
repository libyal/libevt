/*
 * Tools path_handle type test program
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
#include <system_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "evt_test_libcerror.h"
#include "evt_test_macros.h"
#include "evt_test_memory.h"
#include "evt_test_unused.h"

#include "../evttools/evttools_libcdirectory.h"
#include "../evttools/path_handle.h"

/* Tests the path_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_path_handle_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	path_handle_t *path_handle      = NULL;
	int result                      = 0;

#if defined( HAVE_EVT_TEST_MEMORY )
	int number_of_malloc_fail_tests = 1;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = path_handle_initialize(
	          &path_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "path_handle",
	 path_handle );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = path_handle_free(
	          &path_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "path_handle",
	 path_handle );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = path_handle_initialize(
	          NULL,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	path_handle = (path_handle_t *) 0x12345678UL;

	result = path_handle_initialize(
	          &path_handle,
	          &error );

	path_handle = NULL;

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_EVT_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test path_handle_initialize with malloc failing
		 */
		evt_test_malloc_attempts_before_fail = test_number;

		result = path_handle_initialize(
		          &path_handle,
		          &error );

		if( evt_test_malloc_attempts_before_fail != -1 )
		{
			evt_test_malloc_attempts_before_fail = -1;

			if( path_handle != NULL )
			{
				path_handle_free(
				 &path_handle,
				 NULL );
			}
		}
		else
		{
			EVT_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			EVT_TEST_ASSERT_IS_NULL(
			 "path_handle",
			 path_handle );

			EVT_TEST_ASSERT_IS_NOT_NULL(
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
		/* Test path_handle_initialize with memset failing
		 */
		evt_test_memset_attempts_before_fail = test_number;

		result = path_handle_initialize(
		          &path_handle,
		          &error );

		if( evt_test_memset_attempts_before_fail != -1 )
		{
			evt_test_memset_attempts_before_fail = -1;

			if( path_handle != NULL )
			{
				path_handle_free(
				 &path_handle,
				 NULL );
			}
		}
		else
		{
			EVT_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			EVT_TEST_ASSERT_IS_NULL(
			 "path_handle",
			 path_handle );

			EVT_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_EVT_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( path_handle != NULL )
	{
		path_handle_free(
		 &path_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the path_handle_free function
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_path_handle_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = path_handle_free(
	          NULL,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the path_handle_get_directory_entry_name_by_name_no_case function
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_path_handle_get_directory_entry_name_by_name_no_case(
      void )
{
	system_character_t entry_name[ 32 ] = { 0 };

	FILE *file_stream             = NULL;
	libcerror_error_t *error      = NULL;
	path_handle_t *path_handle    = NULL;
	int result                    = 0;

#if defined( HAVE_EVT_TEST_MEMORY )
	int test_number               = 0;
#endif

	/* Test error cases
	 */
	result = path_handle_get_directory_entry_name_by_name_no_case(
	          NULL,
	          _SYSTEM_STRING( "." ),
	          1,
	          entry_name,
	          sizeof( entry_name ) / sizeof( system_character_t ),
	          LIBCDIRECTORY_ENTRY_TYPE_FILE,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = path_handle_initialize(
	          &path_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "path_handle",
	 path_handle );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = path_handle_get_directory_entry_name_by_name_no_case(
	          path_handle,
	          _SYSTEM_STRING( "." ),
	          (size_t) -1,
	          entry_name,
	          sizeof( entry_name ) / sizeof( system_character_t ),
	          LIBCDIRECTORY_ENTRY_TYPE_FILE,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = path_handle_get_directory_entry_name_by_name_no_case(
	          path_handle,
	          _SYSTEM_STRING( "." ),
	          1,
	          NULL,
	          sizeof( entry_name ) / sizeof( system_character_t ),
	          LIBCDIRECTORY_ENTRY_TYPE_FILE,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = path_handle_get_directory_entry_name_by_name_no_case(
	          path_handle,
	          _SYSTEM_STRING( "." ),
	          1,
	          entry_name,
	          (size_t) -1,
	          LIBCDIRECTORY_ENTRY_TYPE_FILE,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test nonexistent directory
	 */
	result = path_handle_get_directory_entry_name_by_name_no_case(
	          path_handle,
	          _SYSTEM_STRING( "nonexistent_evt_test_dir_12345" ),
	          30,
	          entry_name,
	          8,
	          LIBCDIRECTORY_ENTRY_TYPE_FILE,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test regular cases: not found
	 */
	result = path_handle_get_directory_entry_name_by_name_no_case(
	          path_handle,
	          _SYSTEM_STRING( "." ),
	          1,
	          entry_name,
	          8,
	          LIBCDIRECTORY_ENTRY_TYPE_FILE,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases: case-insensitive match on temporary file
	 */
	file_stream = fopen(
	               "evt_test_path_case.tmp",
	               "wb" );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	fclose(
	 file_stream );

	file_stream = NULL;

	if( system_string_copy(
	     entry_name,
	     _SYSTEM_STRING( "EVT_TEST_PATH_CASE.TMP" ),
	     23 ) == NULL )
	{
		goto on_error;
	}
	result = path_handle_get_directory_entry_name_by_name_no_case(
	          path_handle,
	          _SYSTEM_STRING( "." ),
	          1,
	          entry_name,
	          23,
	          LIBCDIRECTORY_ENTRY_TYPE_FILE,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_EVT_TEST_MEMORY )

	for( test_number = 0;
	     test_number < 4;
	     test_number++ )
	{
		if( system_string_copy(
		     entry_name,
		     _SYSTEM_STRING( "EVT_TEST_PATH_CASE.TMP" ),
		     23 ) == NULL )
		{
			goto on_error;
		}
		evt_test_malloc_attempts_before_fail = test_number;

		result = path_handle_get_directory_entry_name_by_name_no_case(
		          path_handle,
		          _SYSTEM_STRING( "." ),
		          1,
		          entry_name,
		          23,
		          LIBCDIRECTORY_ENTRY_TYPE_FILE,
		          &error );

		if( evt_test_malloc_attempts_before_fail != -1 )
		{
			evt_test_malloc_attempts_before_fail = -1;
		}
		else
		{
			EVT_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			EVT_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_EVT_TEST_MEMORY ) */

	remove(
	 "evt_test_path_case.tmp" );

	result = path_handle_free(
	          &path_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "path_handle",
	 path_handle );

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
	if( file_stream != NULL )
	{
		fclose(
		 file_stream );
	}
	remove(
	 "evt_test_path_case.tmp" );

	if( path_handle != NULL )
	{
		path_handle_free(
		 &path_handle,
		 NULL );
	}
	return( 0 );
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
	 "path_handle_initialize",
	 evt_test_tools_path_handle_initialize );

	EVT_TEST_RUN(
	 "path_handle_free",
	 evt_test_tools_path_handle_free );

	EVT_TEST_RUN(
	 "path_handle_get_directory_entry_name_by_name_no_case",
	 evt_test_tools_path_handle_get_directory_entry_name_by_name_no_case );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

