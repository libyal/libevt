/*
 * Tools message_handle type test program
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
#include <system_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "evt_test_libcerror.h"
#include "evt_test_libevt.h"
#include "evt_test_macros.h"
#include "evt_test_memory.h"
#include "evt_test_unused.h"

#include "../evttools/message_handle.h"

/* Tests the message_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_message_handle_initialize(
     void )
{
	libcerror_error_t *error         = NULL;
	message_handle_t *message_handle = NULL;
	int result                       = 0;

#if defined( HAVE_EVT_TEST_MEMORY )
	int number_of_malloc_fail_tests  = 10;
	int number_of_memset_fail_tests  = 1;
	int test_number                  = 0;
#endif

	/* Test regular cases
	 */
	result = message_handle_initialize(
	          &message_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "message_handle",
	 message_handle );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_free(
	          &message_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "message_handle",
	 message_handle );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = message_handle_initialize(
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

	message_handle = (message_handle_t *) 0x12345678UL;

	result = message_handle_initialize(
	          &message_handle,
	          &error );

	message_handle = NULL;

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
		/* Test message_handle_initialize with malloc failing
		 */
		evt_test_malloc_attempts_before_fail = test_number;

		result = message_handle_initialize(
		          &message_handle,
		          &error );

		if( evt_test_malloc_attempts_before_fail != -1 )
		{
			evt_test_malloc_attempts_before_fail = -1;

			if( message_handle != NULL )
			{
				message_handle_free(
				 &message_handle,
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
			 "message_handle",
			 message_handle );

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
		/* Test message_handle_initialize with memset failing
		 */
		evt_test_memset_attempts_before_fail = test_number;

		result = message_handle_initialize(
		          &message_handle,
		          &error );

		if( evt_test_memset_attempts_before_fail != -1 )
		{
			evt_test_memset_attempts_before_fail = -1;

			if( message_handle != NULL )
			{
				message_handle_free(
				 &message_handle,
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
			 "message_handle",
			 message_handle );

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
	if( message_handle != NULL )
	{
		message_handle_free(
		 &message_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the message_handle_free function
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_message_handle_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = message_handle_free(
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

/* Tests the message_handle_get_value_by_provider_identifier function
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_message_handle_get_value_by_provider_identifier(
      void )
{
	libcerror_error_t *error             = NULL;
	message_handle_t *message_handle     = NULL;
	system_character_t *value_string     = NULL;
	size_t value_string_size             = 0;
	int result                           = 0;

	/* Test error cases
	 */
	result = message_handle_get_value_by_provider_identifier(
	          NULL,
	          _SYSTEM_STRING( "provider" ),
	          8,
	          _SYSTEM_STRING( "value" ),
	          5,
	          &value_string,
	          &value_string_size,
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

	result = message_handle_initialize(
	          &message_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "message_handle",
	 message_handle );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_get_value_by_provider_identifier(
	          message_handle,
	          _SYSTEM_STRING( "provider" ),
	          8,
	          _SYSTEM_STRING( "value" ),
	          5,
	          NULL,
	          &value_string_size,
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

	result = message_handle_get_value_by_provider_identifier(
	          message_handle,
	          _SYSTEM_STRING( "provider" ),
	          8,
	          _SYSTEM_STRING( "value" ),
	          5,
	          &value_string,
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

	value_string = (system_character_t *) 0x12345678UL;

	result = message_handle_get_value_by_provider_identifier(
	          message_handle,
	          _SYSTEM_STRING( "provider" ),
	          8,
	          _SYSTEM_STRING( "value" ),
	          5,
	          &value_string,
	          &value_string_size,
	          &error );

	value_string = NULL;

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test regular cases
	 */
	result = message_handle_get_value_by_provider_identifier(
	          message_handle,
	          _SYSTEM_STRING( "provider" ),
	          8,
	          _SYSTEM_STRING( "value" ),
	          5,
	          &value_string,
	          &value_string_size,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_free(
	          &message_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "message_handle",
	 message_handle );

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
	if( value_string != NULL )
	{
		memory_free(
		 value_string );
	}
	if( message_handle != NULL )
	{
		message_handle_free(
		 &message_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the message_handle_get_resource_file_path function
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_message_handle_get_resource_file_path(
      void )
{
	libcerror_error_t *error               = NULL;
	message_handle_t *message_handle       = NULL;
	system_character_t *resource_file_path = NULL;
	size_t resource_file_path_size         = 0;
	int result                             = 0;

	/* Test error cases
	 */
	result = message_handle_get_resource_file_path(
	          NULL,
	          _SYSTEM_STRING( "no-such-file.dll" ),
	          16,
	          NULL,
	          0,
	          &resource_file_path,
	          &resource_file_path_size,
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

	result = message_handle_initialize(
	          &message_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "message_handle",
	 message_handle );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_get_resource_file_path(
	          message_handle,
	          NULL,
	          0,
	          NULL,
	          0,
	          &resource_file_path,
	          &resource_file_path_size,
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

	result = message_handle_get_resource_file_path(
	          message_handle,
	          _SYSTEM_STRING( "no-such-file.dll" ),
	          16,
	          NULL,
	          0,
	          &resource_file_path,
	          &resource_file_path_size,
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

	result = message_handle_free(
	          &message_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "message_handle",
	 message_handle );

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
	if( resource_file_path != NULL )
	{
		memory_free(
		 resource_file_path );
	}
	if( message_handle != NULL )
	{
		message_handle_free(
		 &message_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the message_handle_get_resource_file function
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_message_handle_get_resource_file(
      void )
{
	libcerror_error_t *error         = NULL;
	message_handle_t *message_handle = NULL;
	resource_file_t *resource_file   = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = message_handle_get_resource_file(
	          NULL,
	          _SYSTEM_STRING( "no-such-file.dll" ),
	          16,
	          _SYSTEM_STRING( "no-such-file.dll" ),
	          &resource_file,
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

	result = message_handle_initialize(
	          &message_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "message_handle",
	 message_handle );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_get_resource_file(
	          message_handle,
	          _SYSTEM_STRING( "no-such-file.dll" ),
	          16,
	          _SYSTEM_STRING( "no-such-file.dll" ),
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

	result = message_handle_get_resource_file(
	          message_handle,
	          NULL,
	          0,
	          _SYSTEM_STRING( "no-such-file.dll" ),
	          &resource_file,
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

	result = message_handle_get_resource_file(
	          message_handle,
	          _SYSTEM_STRING( "no-such-file.dll" ),
	          16,
	          _SYSTEM_STRING( "no-such-file.dll" ),
	          &resource_file,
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

	result = message_handle_free(
	          &message_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "message_handle",
	 message_handle );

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
	if( resource_file != NULL )
	{
		resource_file_free(
		 &resource_file,
		 NULL );
	}
	if( message_handle != NULL )
	{
		message_handle_free(
		 &message_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the message_handle_get_resource_file_from_cache function
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_message_handle_get_resource_file_from_cache(
      void )
{
	libcerror_error_t *error         = NULL;
	message_handle_t *message_handle = NULL;
	resource_file_t *resource_file   = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = message_handle_get_resource_file_from_cache(
	          NULL,
	          _SYSTEM_STRING( "no-such-file.dll" ),
	          16,
	          &resource_file,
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

	result = message_handle_initialize(
	          &message_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "message_handle",
	 message_handle );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_get_resource_file_from_cache(
	          message_handle,
	          _SYSTEM_STRING( "no-such-file.dll" ),
	          16,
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

	/* Test regular cases
	 */
	result = message_handle_get_resource_file_from_cache(
	          message_handle,
	          _SYSTEM_STRING( "no-such-file.dll" ),
	          16,
	          &resource_file,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVT_TEST_ASSERT_IS_NULL(
	 "resource_file",
	 resource_file );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_free(
	          &message_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "message_handle",
	 message_handle );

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
	if( resource_file != NULL )
	{
		resource_file_free(
		 &resource_file,
		 NULL );
	}
	if( message_handle != NULL )
	{
		message_handle_free(
		 &message_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the message_handle_get_mui_resource_file function
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_message_handle_get_mui_resource_file(
      void )
{
	libcerror_error_t *error         = NULL;
	message_handle_t *message_handle = NULL;
	resource_file_t *resource_file   = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = message_handle_get_mui_resource_file(
	          NULL,
	          _SYSTEM_STRING( "no-such-file.mui" ),
	          16,
	          _SYSTEM_STRING( "no-such-file.mui" ),
	          &resource_file,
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

	result = message_handle_initialize(
	          &message_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "message_handle",
	 message_handle );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_get_mui_resource_file(
	          message_handle,
	          _SYSTEM_STRING( "no-such-file.mui" ),
	          16,
	          _SYSTEM_STRING( "no-such-file.mui" ),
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

	result = message_handle_get_mui_resource_file(
	          message_handle,
	          NULL,
	          0,
	          _SYSTEM_STRING( "no-such-file.mui" ),
	          &resource_file,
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

	result = message_handle_get_mui_resource_file(
	          message_handle,
	          _SYSTEM_STRING( "no-such-file.mui" ),
	          16,
	          _SYSTEM_STRING( "no-such-file.mui" ),
	          &resource_file,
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

	result = message_handle_free(
	          &message_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "message_handle",
	 message_handle );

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
	if( resource_file != NULL )
	{
		resource_file_free(
		 &resource_file,
		 NULL );
	}
	if( message_handle != NULL )
	{
		message_handle_free(
		 &message_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the message_handle_get_mui_resource_file_from_cache function
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_message_handle_get_mui_resource_file_from_cache(
      void )
{
	libcerror_error_t *error         = NULL;
	message_handle_t *message_handle = NULL;
	resource_file_t *resource_file   = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = message_handle_get_mui_resource_file_from_cache(
	          NULL,
	          _SYSTEM_STRING( "no-such-file.mui" ),
	          16,
	          &resource_file,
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

	result = message_handle_initialize(
	          &message_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "message_handle",
	 message_handle );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_get_mui_resource_file_from_cache(
	          message_handle,
	          _SYSTEM_STRING( "no-such-file.mui" ),
	          16,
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

	/* Test regular cases
	 */
	result = message_handle_get_mui_resource_file_from_cache(
	          message_handle,
	          _SYSTEM_STRING( "no-such-file.mui" ),
	          16,
	          &resource_file,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVT_TEST_ASSERT_IS_NULL(
	 "resource_file",
	 resource_file );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_free(
	          &message_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "message_handle",
	 message_handle );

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
	if( resource_file != NULL )
	{
		resource_file_free(
		 &resource_file,
		 NULL );
	}
	if( message_handle != NULL )
	{
		message_handle_free(
		 &message_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the message_handle_get_message_string_from_resource_file function
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_message_handle_get_message_string_from_resource_file(
      void )
{
	libcerror_error_t *error         = NULL;
	message_handle_t *message_handle = NULL;
	message_string_t *message_string = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = message_handle_get_message_string_from_resource_file(
	          NULL,
	          _SYSTEM_STRING( "no-such-file.dll" ),
	          16,
	          0x00000001UL,
	          &message_string,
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

	result = message_handle_initialize(
	          &message_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "message_handle",
	 message_handle );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_get_message_string_from_resource_file(
	          message_handle,
	          NULL,
	          0,
	          0x00000001UL,
	          &message_string,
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

	result = message_handle_get_message_string_from_resource_file(
	          message_handle,
	          _SYSTEM_STRING( "no-such-file.dll" ),
	          16,
	          0x00000001UL,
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

	result = message_handle_get_message_string_from_resource_file(
	          message_handle,
	          _SYSTEM_STRING( "no-such-file.dll" ),
	          16,
	          0x00000001UL,
	          &message_string,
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

	result = message_handle_free(
	          &message_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "message_handle",
	 message_handle );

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
	if( message_string != NULL )
	{
		message_string_free(
		 &message_string,
		 NULL );
	}
	if( message_handle != NULL )
	{
		message_handle_free(
		 &message_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the message_handle_get_message_string function
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_message_handle_get_message_string(
      void )
{
	libcerror_error_t *error         = NULL;
	message_handle_t *message_handle = NULL;
	message_string_t *message_string = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = message_handle_get_message_string(
	          NULL,
	          _SYSTEM_STRING( "no-such-file.dll" ),
	          16,
	          0x00000001UL,
	          &message_string,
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

	result = message_handle_initialize(
	          &message_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "message_handle",
	 message_handle );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_get_message_string(
	          message_handle,
	          _SYSTEM_STRING( "no-such-file.dll" ),
	          16,
	          0x00000001UL,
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

	result = message_handle_get_message_string(
	          message_handle,
	          NULL,
	          0,
	          0x00000001UL,
	          &message_string,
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

	result = message_handle_get_message_string(
	          message_handle,
	          _SYSTEM_STRING( "no-such-file.dll" ),
	          16,
	          0x00000001UL,
	          &message_string,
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

	result = message_handle_free(
	          &message_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "message_handle",
	 message_handle );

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
	if( message_string != NULL )
	{
		message_string_free(
		 &message_string,
		 NULL );
	}
	if( message_handle != NULL )
	{
		message_handle_free(
		 &message_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the message_handle_get_resource_file_by_provider_identifier function
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_message_handle_get_resource_file_by_provider_identifier(
      void )
{
	libcerror_error_t *error         = NULL;
	message_handle_t *message_handle = NULL;
	resource_file_t *resource_file   = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = message_handle_get_resource_file_by_provider_identifier(
	          NULL,
	          _SYSTEM_STRING( "no-such-file.dll" ),
	          16,
	          NULL,
	          0,
	          &resource_file,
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

	result = message_handle_initialize(
	          &message_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "message_handle",
	 message_handle );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_get_resource_file_by_provider_identifier(
	          message_handle,
	          _SYSTEM_STRING( "no-such-file.dll" ),
	          16,
	          NULL,
	          0,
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

	result = message_handle_get_resource_file_by_provider_identifier(
	          message_handle,
	          NULL,
	          0,
	          NULL,
	          0,
	          &resource_file,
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

	result = message_handle_get_resource_file_by_provider_identifier(
	          message_handle,
	          _SYSTEM_STRING( "no-such-file.dll" ),
	          16,
	          NULL,
	          0,
	          &resource_file,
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

	result = message_handle_free(
	          &message_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "message_handle",
	 message_handle );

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
	if( resource_file != NULL )
	{
		resource_file_free(
		 &resource_file,
		 NULL );
	}
	if( message_handle != NULL )
	{
		message_handle_free(
		 &message_handle,
		 NULL );
	}
	return( 0 );
}

/* Helper to allocate an 8-byte aligned cell in a synthetic REGF hive bin
 * Returns the hbin-relative offset of the allocated cell
 */
uint32_t evt_test_mh_regf_alloc_cell(
          uint8_t *hbin,
          uint32_t *cursor,
          uint32_t payload_size )
{
	uint32_t cell_offset = *cursor;
	uint32_t cell_size   = ( 4 + payload_size + 7 ) & ~7UL;
	uint32_t neg_size    = (uint32_t) ( -(int32_t) cell_size );

	byte_stream_copy_from_uint32_little_endian(
	 &( hbin[ cell_offset ] ),
	 neg_size );

	*cursor += cell_size;

	return( cell_offset );
}

/* Helper to write a named key ("nk") cell in a synthetic REGF hive bin
 * Returns the hbin-relative offset of the key cell
 */
uint32_t evt_test_mh_regf_write_nk(
          uint8_t *hbin,
          uint32_t *cursor,
          const char *name,
          uint16_t flags,
          uint32_t parent_offset,
          uint32_t num_subkeys,
          uint32_t subkeys_list_offset,
          uint32_t num_values,
          uint32_t values_list_offset )
{
	size_t name_length   = narrow_string_length( name );
	uint32_t cell_offset = evt_test_mh_regf_alloc_cell(
	                        hbin,
	                        cursor,
	                        (uint32_t) ( 76 + name_length ) );
	uint8_t *nk          = &( hbin[ cell_offset + 4 ] );

	nk[ 0 ] = 'n';
	nk[ 1 ] = 'k';
	byte_stream_copy_from_uint16_little_endian( &( nk[ 2 ] ), flags );
	byte_stream_copy_from_uint32_little_endian( &( nk[ 16 ] ), parent_offset );
	byte_stream_copy_from_uint32_little_endian( &( nk[ 20 ] ), num_subkeys );
	byte_stream_copy_from_uint32_little_endian( &( nk[ 28 ] ), subkeys_list_offset );
	byte_stream_copy_from_uint32_little_endian( &( nk[ 32 ] ), 0xffffffffUL );
	byte_stream_copy_from_uint32_little_endian( &( nk[ 36 ] ), num_values );
	byte_stream_copy_from_uint32_little_endian( &( nk[ 40 ] ), values_list_offset );
	byte_stream_copy_from_uint32_little_endian( &( nk[ 44 ] ), 0xffffffffUL );
	byte_stream_copy_from_uint32_little_endian( &( nk[ 48 ] ), 0xffffffffUL );
	byte_stream_copy_from_uint16_little_endian( &( nk[ 72 ] ), (uint16_t) name_length );

	if( memory_copy(
	     &( nk[ 76 ] ),
	     name,
	     name_length ) == NULL )
	{
		return( 0 );
	}
	return( cell_offset );
}

/* Helper to write a subkey list ("li") cell in a synthetic REGF hive bin
 * Returns the hbin-relative offset of the list cell
 */
uint32_t evt_test_mh_regf_write_li(
          uint8_t *hbin,
          uint32_t *cursor,
          const uint32_t *offsets,
          uint16_t count )
{
	uint32_t cell_offset = evt_test_mh_regf_alloc_cell(
	                        hbin,
	                        cursor,
	                        4 + ( (uint32_t) count * 4 ) );
	uint8_t *li          = &( hbin[ cell_offset + 4 ] );
	uint16_t index       = 0;

	li[ 0 ] = 'l';
	li[ 1 ] = 'i';
	byte_stream_copy_from_uint16_little_endian( &( li[ 2 ] ), count );

	for( index = 0;
	     index < count;
	     index++ )
	{
		byte_stream_copy_from_uint32_little_endian(
		 &( li[ 4 + ( index * 4 ) ] ),
		 offsets[ index ] );
	}
	return( cell_offset );
}

/* Helper to write a UTF-16LE string value key ("vk") cell
 * Returns the hbin-relative offset of the vk cell
 */
uint32_t evt_test_mh_regf_write_str_vk(
          uint8_t *hbin,
          uint32_t *cursor,
          const char *name,
          const char *ascii_value,
          uint32_t value_type )
{
	size_t char_index  = 0;
	size_t name_length = narrow_string_length( name );
	size_t val_length  = narrow_string_length( ascii_value ) + 1;
	uint32_t data_size = (uint32_t) ( val_length * 2 );
	uint32_t data_off  = evt_test_mh_regf_alloc_cell(
	                      hbin,
	                      cursor,
	                      data_size );
	uint32_t vk_off    = evt_test_mh_regf_alloc_cell(
	                      hbin,
	                      cursor,
	                      (uint32_t) ( 20 + name_length ) );
	uint8_t *vk        = &( hbin[ vk_off + 4 ] );

	for( char_index = 0;
	     char_index < val_length;
	     char_index++ )
	{
		hbin[ data_off + 4 + ( char_index * 2 ) ]     = (uint8_t) ascii_value[ char_index ];
		hbin[ data_off + 4 + ( char_index * 2 ) + 1 ] = 0;
	}
	vk[ 0 ] = 'v';
	vk[ 1 ] = 'k';
	byte_stream_copy_from_uint16_little_endian( &( vk[ 2 ] ), (uint16_t) name_length );
	byte_stream_copy_from_uint32_little_endian( &( vk[ 4 ] ), data_size );
	byte_stream_copy_from_uint32_little_endian( &( vk[ 8 ] ), data_off );
	byte_stream_copy_from_uint32_little_endian( &( vk[ 12 ] ), value_type );
	byte_stream_copy_from_uint16_little_endian( &( vk[ 16 ] ), 1 );

	if( memory_copy(
	     &( vk[ 20 ] ),
	     name,
	     name_length ) == NULL )
	{
		return( 0 );
	}
	return( vk_off );
}

/* Helper to write a value list cell
 * Returns the hbin-relative offset of the value list cell
 */
uint32_t evt_test_mh_regf_write_vl(
          uint8_t *hbin,
          uint32_t *cursor,
          const uint32_t *vk_offsets,
          uint32_t count )
{
	uint32_t vl_offset = evt_test_mh_regf_alloc_cell(
	                      hbin,
	                      cursor,
	                      count * 4 );
	uint32_t index     = 0;

	for( index = 0;
	     index < count;
	     index++ )
	{
		byte_stream_copy_from_uint32_little_endian(
		 &( hbin[ vl_offset + 4 + ( index * 4 ) ] ),
		 vk_offsets[ index ] );
	}
	return( vl_offset );
}

/* Helper to finalize and write an 8192-byte synthetic REGF hive
 * Returns 1 if successful or 0 if not
 */
int evt_test_mh_regf_finish_and_write(
     uint8_t *hive,
     uint32_t cursor,
     const char *filename )
{
	FILE *file_stream   = NULL;
	uint32_t checksum   = 0;
	uint32_t free_size  = 4096 - cursor;
	uint32_t word_value = 0;
	size_t offset       = 0;

	hive[ 0 ] = 'r';
	hive[ 1 ] = 'e';
	hive[ 2 ] = 'g';
	hive[ 3 ] = 'f';
	byte_stream_copy_from_uint32_little_endian( &( hive[ 4 ] ), 1 );
	byte_stream_copy_from_uint32_little_endian( &( hive[ 8 ] ), 1 );
	byte_stream_copy_from_uint32_little_endian( &( hive[ 20 ] ), 1 );
	byte_stream_copy_from_uint32_little_endian( &( hive[ 24 ] ), 5 );
	byte_stream_copy_from_uint32_little_endian( &( hive[ 36 ] ), 0x20 );
	byte_stream_copy_from_uint32_little_endian( &( hive[ 40 ] ), 0x1000 );

	for( offset = 0;
	     offset < 508;
	     offset += 4 )
	{
		byte_stream_copy_to_uint32_little_endian(
		 &( hive[ offset ] ),
		 word_value );

		checksum ^= word_value;
	}
	byte_stream_copy_from_uint32_little_endian( &( hive[ 508 ] ), checksum );

	hive[ 4096 ] = 'h';
	hive[ 4097 ] = 'b';
	hive[ 4098 ] = 'i';
	hive[ 4099 ] = 'n';
	byte_stream_copy_from_uint32_little_endian( &( hive[ 4096 + 4 ] ), 0 );
	byte_stream_copy_from_uint32_little_endian( &( hive[ 4096 + 8 ] ), 0x1000 );
	byte_stream_copy_from_uint32_little_endian( &( hive[ 4096 + cursor ] ), free_size );

	file_stream = fopen(
	               filename,
	               "wb" );

	if( file_stream == NULL )
	{
		return( 0 );
	}
	fwrite(
	 hive,
	 1,
	 8192,
	 file_stream );

	fclose(
	 file_stream );

	return( 1 );
}

/* Writes a minimal synthetic PE32 DLL with RT_MESSAGETABLE, MUI, and WEVT_TEMPLATE
 * Returns 1 if successful or 0 if not
 */
int evt_test_mh_write_pe_dll(
     const char *filename )
{
	uint8_t pe_data[ 1536 ];
	uint8_t msg_table[ 96 ] = {
		0x02, 0x00, 0x00, 0x00,
		0x01, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x1c, 0x00, 0x00, 0x00,
		0xe8, 0x03, 0x00, 0x40, 0xe8, 0x03, 0x00, 0x40, 0x3c, 0x00, 0x00, 0x00,
		0x20, 0x00, 0x01, 0x00,
		0x43, 0x00, 0x61, 0x00, 0x74, 0x00, 0x65, 0x00, 0x67, 0x00, 0x6f, 0x00, 0x72, 0x00, 0x79, 0x00,
		0x20, 0x00, 0x25, 0x00, 0x31, 0x00, 0x0d, 0x00, 0x0a, 0x00, 0x00, 0x00,
		0x24, 0x00, 0x01, 0x00,
		0x45, 0x00, 0x76, 0x00, 0x65, 0x00, 0x6e, 0x00, 0x74, 0x00, 0x20, 0x00, 0x25, 0x00, 0x31, 0x00,
		0x20, 0x00, 0x25, 0x00, 0x32, 0x00, 0x0d, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

	uint8_t guid[ 16 ] = {
		0x11, 0x11, 0x11, 0x11, 0x22, 0x22, 0x33, 0x33,
		0x44, 0x44, 0x55, 0x55, 0x55, 0x55, 0x55, 0x55 };

	uint8_t mui_name[ 8 ] = {
		0x03, 0x00, 0x4d, 0x00, 0x55, 0x00, 0x49, 0x00 };

	uint8_t wevt_name[ 28 ] = {
		0x0d, 0x00,
		0x57, 0x00, 0x45, 0x00, 0x56, 0x00, 0x54, 0x00, 0x5f, 0x00, 0x54, 0x00, 0x45, 0x00,
		0x4d, 0x00, 0x50, 0x00, 0x4c, 0x00, 0x41, 0x00, 0x54, 0x00, 0x45, 0x00 };

	FILE *file_stream = NULL;
	uint8_t *mui      = NULL;
	uint8_t *rsrc     = NULL;
	uint8_t *wevt     = NULL;

	if( memory_set(
	     pe_data,
	     0,
	     sizeof( pe_data ) ) == NULL )
	{
		return( 0 );
	}
	pe_data[ 0 ] = 'M';
	pe_data[ 1 ] = 'Z';
	byte_stream_copy_from_uint16_little_endian( &( pe_data[ 0x18 ] ), 0x0040 );
	byte_stream_copy_from_uint32_little_endian( &( pe_data[ 0x3c ] ), 0x00000080UL );

	pe_data[ 0x80 ] = 'P';
	pe_data[ 0x81 ] = 'E';
	byte_stream_copy_from_uint16_little_endian( &( pe_data[ 0x84 ] ), 0x014c );
	byte_stream_copy_from_uint16_little_endian( &( pe_data[ 0x86 ] ), 1 );
	byte_stream_copy_from_uint16_little_endian( &( pe_data[ 0x94 ] ), 224 );
	byte_stream_copy_from_uint16_little_endian( &( pe_data[ 0x96 ] ), 0x2102 );

	byte_stream_copy_from_uint16_little_endian( &( pe_data[ 0x98 ] ), 0x010b );
	byte_stream_copy_from_uint32_little_endian( &( pe_data[ 0xb4 ] ), 0x10000000UL );
	byte_stream_copy_from_uint32_little_endian( &( pe_data[ 0xb8 ] ), 0x00001000UL );
	byte_stream_copy_from_uint32_little_endian( &( pe_data[ 0xbc ] ), 0x00000200UL );
	byte_stream_copy_from_uint32_little_endian( &( pe_data[ 0xd0 ] ), 0x00002000UL );
	byte_stream_copy_from_uint32_little_endian( &( pe_data[ 0xd4 ] ), 0x00000200UL );
	byte_stream_copy_from_uint32_little_endian( &( pe_data[ 0xf4 ] ), 16 );
	byte_stream_copy_from_uint32_little_endian( &( pe_data[ 0x108 ] ), 0x00001000UL );
	byte_stream_copy_from_uint32_little_endian( &( pe_data[ 0x10c ] ), 0x00000400UL );

	if( memory_copy(
	     &( pe_data[ 0x178 ] ),
	     ".rsrc",
	     5 ) == NULL )
	{
		return( 0 );
	}
	byte_stream_copy_from_uint32_little_endian( &( pe_data[ 0x180 ] ), 0x00000400UL );
	byte_stream_copy_from_uint32_little_endian( &( pe_data[ 0x184 ] ), 0x00001000UL );
	byte_stream_copy_from_uint32_little_endian( &( pe_data[ 0x188 ] ), 0x00000400UL );
	byte_stream_copy_from_uint32_little_endian( &( pe_data[ 0x18c ] ), 0x00000200UL );
	byte_stream_copy_from_uint32_little_endian( &( pe_data[ 0x19c ] ), 0x40000040UL );

	rsrc = &( pe_data[ 0x200 ] );
	byte_stream_copy_from_uint16_little_endian( &( rsrc[ 12 ] ), 2 );
	byte_stream_copy_from_uint16_little_endian( &( rsrc[ 14 ] ), 1 );
	byte_stream_copy_from_uint32_little_endian( &( rsrc[ 16 ] ), 0x80000000UL | 232 );
	byte_stream_copy_from_uint32_little_endian( &( rsrc[ 20 ] ), 0x80000000UL | 40 );
	byte_stream_copy_from_uint32_little_endian( &( rsrc[ 24 ] ), 0x80000000UL | 240 );
	byte_stream_copy_from_uint32_little_endian( &( rsrc[ 28 ] ), 0x80000000UL | 64 );
	byte_stream_copy_from_uint32_little_endian( &( rsrc[ 32 ] ), 11 );
	byte_stream_copy_from_uint32_little_endian( &( rsrc[ 36 ] ), 0x80000000UL | 88 );

	byte_stream_copy_from_uint16_little_endian( &( rsrc[ 40 + 14 ] ), 1 );
	byte_stream_copy_from_uint32_little_endian( &( rsrc[ 40 + 16 ] ), 1 );
	byte_stream_copy_from_uint32_little_endian( &( rsrc[ 40 + 20 ] ), 0x80000000UL | 112 );
	byte_stream_copy_from_uint16_little_endian( &( rsrc[ 64 + 14 ] ), 1 );
	byte_stream_copy_from_uint32_little_endian( &( rsrc[ 64 + 16 ] ), 1 );
	byte_stream_copy_from_uint32_little_endian( &( rsrc[ 64 + 20 ] ), 0x80000000UL | 136 );
	byte_stream_copy_from_uint16_little_endian( &( rsrc[ 88 + 14 ] ), 1 );
	byte_stream_copy_from_uint32_little_endian( &( rsrc[ 88 + 16 ] ), 1 );
	byte_stream_copy_from_uint32_little_endian( &( rsrc[ 88 + 20 ] ), 0x80000000UL | 160 );

	byte_stream_copy_from_uint16_little_endian( &( rsrc[ 112 + 14 ] ), 1 );
	byte_stream_copy_from_uint32_little_endian( &( rsrc[ 112 + 16 ] ), 0x0409 );
	byte_stream_copy_from_uint32_little_endian( &( rsrc[ 112 + 20 ] ), 184 );
	byte_stream_copy_from_uint16_little_endian( &( rsrc[ 136 + 14 ] ), 1 );
	byte_stream_copy_from_uint32_little_endian( &( rsrc[ 136 + 16 ] ), 0x0409 );
	byte_stream_copy_from_uint32_little_endian( &( rsrc[ 136 + 20 ] ), 200 );
	byte_stream_copy_from_uint16_little_endian( &( rsrc[ 160 + 14 ] ), 1 );
	byte_stream_copy_from_uint32_little_endian( &( rsrc[ 160 + 16 ] ), 0x0409 );
	byte_stream_copy_from_uint32_little_endian( &( rsrc[ 160 + 20 ] ), 216 );

	byte_stream_copy_from_uint32_little_endian( &( rsrc[ 184 ] ), 0x1000 + 268 );
	byte_stream_copy_from_uint32_little_endian( &( rsrc[ 188 ] ), 132 );
	byte_stream_copy_from_uint32_little_endian( &( rsrc[ 200 ] ), 0x1000 + 400 );
	byte_stream_copy_from_uint32_little_endian( &( rsrc[ 204 ] ), 188 );
	byte_stream_copy_from_uint32_little_endian( &( rsrc[ 216 ] ), 0x1000 + 588 );
	byte_stream_copy_from_uint32_little_endian( &( rsrc[ 220 ] ), 96 );

	if( memory_copy(
	     &( rsrc[ 232 ] ),
	     mui_name,
	     sizeof( mui_name ) ) == NULL )
	{
		return( 0 );
	}
	if( memory_copy(
	     &( rsrc[ 240 ] ),
	     wevt_name,
	     sizeof( wevt_name ) ) == NULL )
	{
		return( 0 );
	}
	mui = &( rsrc[ 268 ] );
	byte_stream_copy_from_uint32_little_endian( &( mui[ 0 ] ), 0xfecdfecdUL );
	byte_stream_copy_from_uint32_little_endian( &( mui[ 4 ] ), 132 );
	byte_stream_copy_from_uint32_little_endian( &( mui[ 8 ] ), 0x00010000UL );
	byte_stream_copy_from_uint32_little_endian( &( mui[ 16 ] ), 0x00000011UL );

	wevt = &( rsrc[ 400 ] );
	if( memory_copy(
	     &( wevt[ 0 ] ),
	     "CRIM",
	     4 ) == NULL )
	{
		return( 0 );
	}
	byte_stream_copy_from_uint32_little_endian( &( wevt[ 4 ] ), 188 );
	byte_stream_copy_from_uint16_little_endian( &( wevt[ 8 ] ), 3 );
	byte_stream_copy_from_uint16_little_endian( &( wevt[ 10 ] ), 1 );
	byte_stream_copy_from_uint32_little_endian( &( wevt[ 12 ] ), 1 );
	if( memory_copy(
	     &( wevt[ 16 ] ),
	     guid,
	     16 ) == NULL )
	{
		return( 0 );
	}
	byte_stream_copy_from_uint32_little_endian( &( wevt[ 32 ] ), 36 );
	if( memory_copy(
	     &( wevt[ 36 ] ),
	     "WEVT",
	     4 ) == NULL )
	{
		return( 0 );
	}
	byte_stream_copy_from_uint32_little_endian( &( wevt[ 40 ] ), 152 );
	byte_stream_copy_from_uint32_little_endian( &( wevt[ 48 ] ), 2 );
	byte_stream_copy_from_uint32_little_endian( &( wevt[ 56 ] ), 72 );
	byte_stream_copy_from_uint32_little_endian( &( wevt[ 64 ] ), 136 );
	if( memory_copy(
	     &( wevt[ 72 ] ),
	     "EVNT",
	     4 ) == NULL )
	{
		return( 0 );
	}
	byte_stream_copy_from_uint32_little_endian( &( wevt[ 76 ] ), 64 );
	byte_stream_copy_from_uint32_little_endian( &( wevt[ 80 ] ), 1 );
	byte_stream_copy_from_uint16_little_endian( &( wevt[ 88 ] ), 1000 );
	byte_stream_copy_from_uint32_little_endian( &( wevt[ 104 ] ), 0x400003e8UL );
	byte_stream_copy_from_uint32_little_endian( &( wevt[ 108 ] ), 148 );
	if( memory_copy(
	     &( wevt[ 136 ] ),
	     "TTBL",
	     4 ) == NULL )
	{
		return( 0 );
	}
	byte_stream_copy_from_uint32_little_endian( &( wevt[ 140 ] ), 52 );
	byte_stream_copy_from_uint32_little_endian( &( wevt[ 144 ] ), 1 );
	if( memory_copy(
	     &( wevt[ 148 ] ),
	     "TEMP",
	     4 ) == NULL )
	{
		return( 0 );
	}
	byte_stream_copy_from_uint32_little_endian( &( wevt[ 152 ] ), 40 );
	if( memory_copy(
	     &( wevt[ 172 ] ),
	     guid,
	     16 ) == NULL )
	{
		return( 0 );
	}
	if( memory_copy(
	     &( rsrc[ 588 ] ),
	     msg_table,
	     sizeof( msg_table ) ) == NULL )
	{
		return( 0 );
	}

	file_stream = fopen(
	               filename,
	               "wb" );

	if( file_stream == NULL )
	{
		return( 0 );
	}
	fwrite(
	 pe_data,
	 1,
	 sizeof( pe_data ),
	 file_stream );

	fclose(
	 file_stream );

	return( 1 );
}

/* Writes synthetic SOFTWARE and SYSTEM hives for message_handle testing
 * Returns 1 if successful or 0 if not
 */
int evt_test_mh_write_hives(
     const char *software_filename,
     const char *system_filename )
{
	uint8_t hive[ 8192 ];
	uint32_t children[ 3 ];
	uint32_t vks[ 2 ];

	uint8_t *hbin = NULL;
	uint32_t cur  = 0;
	uint32_t k0   = 0;
	uint32_t k1   = 0;
	uint32_t k2   = 0;
	uint32_t k3   = 0;
	uint32_t k4   = 0;
	uint32_t k5   = 0;
	uint32_t k6   = 0;
	uint32_t k7   = 0;
	uint32_t k8   = 0;
	uint32_t k9   = 0;
	uint32_t li   = 0;
	uint32_t vl   = 0;

	/* Build SOFTWARE hive:
	 * $$$PROTO.HIV -> Base -> Microsoft -> Windows NT -> CurrentVersion (SystemRoot="C:\\Windows")
	 *                                   -> Windows -> CurrentVersion -> WINEVT -> Publishers -> {11111111-...}
	 */
	if( memory_set( hive, 0, sizeof( hive ) ) == NULL )
	{
		return( 0 );
	}
	hbin = &( hive[ 4096 ] );
	cur  = 0x20;

	k0 = evt_test_mh_regf_write_nk( hbin, &cur, "$$$PROTO.HIV", 0x002c, 0xffffffffUL, 1, 0xffffffffUL, 0, 0xffffffffUL );
	k1 = evt_test_mh_regf_write_nk( hbin, &cur, "Base", 0x0020, k0, 1, 0xffffffffUL, 0, 0xffffffffUL );
	k2 = evt_test_mh_regf_write_nk( hbin, &cur, "Microsoft", 0x0020, k1, 2, 0xffffffffUL, 0, 0xffffffffUL );
	k3 = evt_test_mh_regf_write_nk( hbin, &cur, "Windows NT", 0x0020, k2, 1, 0xffffffffUL, 0, 0xffffffffUL );

	vks[ 0 ] = evt_test_mh_regf_write_str_vk( hbin, &cur, "SystemRoot", "C:\\Windows", 1 );
	vl       = evt_test_mh_regf_write_vl( hbin, &cur, vks, 1 );
	k4       = evt_test_mh_regf_write_nk( hbin, &cur, "CurrentVersion", 0x0020, k3, 0, 0xffffffffUL, 1, vl );

	k5 = evt_test_mh_regf_write_nk( hbin, &cur, "Windows", 0x0020, k2, 1, 0xffffffffUL, 0, 0xffffffffUL );
	k6 = evt_test_mh_regf_write_nk( hbin, &cur, "CurrentVersion", 0x0020, k5, 1, 0xffffffffUL, 0, 0xffffffffUL );
	k7 = evt_test_mh_regf_write_nk( hbin, &cur, "WINEVT", 0x0020, k6, 1, 0xffffffffUL, 0, 0xffffffffUL );
	k8 = evt_test_mh_regf_write_nk( hbin, &cur, "Publishers", 0x0020, k7, 1, 0xffffffffUL, 0, 0xffffffffUL );

	vks[ 0 ] = evt_test_mh_regf_write_str_vk( hbin, &cur, "MessageFileName", "evt_test_mh_res.dll", 2 );
	vks[ 1 ] = evt_test_mh_regf_write_str_vk( hbin, &cur, "ResourceFileName", "evt_test_mh_res.dll", 2 );
	vl       = evt_test_mh_regf_write_vl( hbin, &cur, vks, 2 );
	k9       = evt_test_mh_regf_write_nk( hbin, &cur, "{11111111-2222-3333-4444-555555555555}", 0x0020, k8, 0, 0xffffffffUL, 2, vl );

	children[ 0 ] = k9;
	li = evt_test_mh_regf_write_li( hbin, &cur, children, 1 );
	byte_stream_copy_from_uint32_little_endian( &( hbin[ k8 + 4 + 28 ] ), li );

	children[ 0 ] = k8;
	li = evt_test_mh_regf_write_li( hbin, &cur, children, 1 );
	byte_stream_copy_from_uint32_little_endian( &( hbin[ k7 + 4 + 28 ] ), li );

	children[ 0 ] = k7;
	li = evt_test_mh_regf_write_li( hbin, &cur, children, 1 );
	byte_stream_copy_from_uint32_little_endian( &( hbin[ k6 + 4 + 28 ] ), li );

	children[ 0 ] = k6;
	li = evt_test_mh_regf_write_li( hbin, &cur, children, 1 );
	byte_stream_copy_from_uint32_little_endian( &( hbin[ k5 + 4 + 28 ] ), li );

	children[ 0 ] = k4;
	li = evt_test_mh_regf_write_li( hbin, &cur, children, 1 );
	byte_stream_copy_from_uint32_little_endian( &( hbin[ k3 + 4 + 28 ] ), li );

	children[ 0 ] = k3;
	children[ 1 ] = k5;
	li = evt_test_mh_regf_write_li( hbin, &cur, children, 2 );
	byte_stream_copy_from_uint32_little_endian( &( hbin[ k2 + 4 + 28 ] ), li );

	children[ 0 ] = k2;
	li = evt_test_mh_regf_write_li( hbin, &cur, children, 1 );
	byte_stream_copy_from_uint32_little_endian( &( hbin[ k1 + 4 + 28 ] ), li );

	children[ 0 ] = k1;
	li = evt_test_mh_regf_write_li( hbin, &cur, children, 1 );
	byte_stream_copy_from_uint32_little_endian( &( hbin[ k0 + 4 + 28 ] ), li );

	if( evt_test_mh_regf_finish_and_write( hive, cur, software_filename ) != 1 )
	{
		return( 0 );
	}
	/* Build SYSTEM hive:
	 * $$$PROTO.HIV -> Base -> Select (Current=1)
	 *                      -> ControlSet001 -> Services -> Eventlog -> System -> LoadPerf (EventMessageFile)
	 *                      -> ControlSet002 -> Services -> Eventlog
	 */
	if( memory_set( hive, 0, sizeof( hive ) ) == NULL )
	{
		return( 0 );
	}
	hbin = &( hive[ 4096 ] );
	cur  = 0x20;

	k0 = evt_test_mh_regf_write_nk( hbin, &cur, "$$$PROTO.HIV", 0x002c, 0xffffffffUL, 1, 0xffffffffUL, 0, 0xffffffffUL );
	k1 = evt_test_mh_regf_write_nk( hbin, &cur, "Base", 0x0020, k0, 3, 0xffffffffUL, 0, 0xffffffffUL );

	/* Select\Current = 1 (inline REG_DWORD)
	 */
	k9 = evt_test_mh_regf_alloc_cell( hbin, &cur, 20 + 7 );
	hbin[ k9 + 4 ] = 'v';
	hbin[ k9 + 5 ] = 'k';
	byte_stream_copy_from_uint16_little_endian( &( hbin[ k9 + 4 + 2 ] ), 7 );
	byte_stream_copy_from_uint32_little_endian( &( hbin[ k9 + 4 + 4 ] ), 0x80000004UL );
	byte_stream_copy_from_uint32_little_endian( &( hbin[ k9 + 4 + 8 ] ), 1 );
	byte_stream_copy_from_uint32_little_endian( &( hbin[ k9 + 4 + 12 ] ), 4 );
	byte_stream_copy_from_uint16_little_endian( &( hbin[ k9 + 4 + 16 ] ), 1 );
	if( memory_copy(
	     &( hbin[ k9 + 4 + 20 ] ),
	     "Current",
	     7 ) == NULL )
	{
		return( 0 );
	}
	vks[ 0 ] = k9;
	vl       = evt_test_mh_regf_write_vl( hbin, &cur, vks, 1 );
	k2       = evt_test_mh_regf_write_nk( hbin, &cur, "Select", 0x0020, k1, 0, 0xffffffffUL, 1, vl );

	k3 = evt_test_mh_regf_write_nk( hbin, &cur, "ControlSet001", 0x0020, k1, 1, 0xffffffffUL, 0, 0xffffffffUL );
	k4 = evt_test_mh_regf_write_nk( hbin, &cur, "Services", 0x0020, k3, 1, 0xffffffffUL, 0, 0xffffffffUL );
	k5 = evt_test_mh_regf_write_nk( hbin, &cur, "Eventlog", 0x0020, k4, 1, 0xffffffffUL, 0, 0xffffffffUL );
	k6 = evt_test_mh_regf_write_nk( hbin, &cur, "System", 0x0020, k5, 1, 0xffffffffUL, 0, 0xffffffffUL );

	vks[ 0 ] = evt_test_mh_regf_write_str_vk( hbin, &cur, "EventMessageFile", "evt_test_mh_res.dll", 2 );
	vl       = evt_test_mh_regf_write_vl( hbin, &cur, vks, 1 );
	k7       = evt_test_mh_regf_write_nk( hbin, &cur, "LoadPerf", 0x0020, k6, 0, 0xffffffffUL, 1, vl );

	k8 = evt_test_mh_regf_write_nk( hbin, &cur, "ControlSet002", 0x0020, k1, 0, 0xffffffffUL, 0, 0xffffffffUL );

	children[ 0 ] = k7;
	li = evt_test_mh_regf_write_li( hbin, &cur, children, 1 );
	byte_stream_copy_from_uint32_little_endian( &( hbin[ k6 + 4 + 28 ] ), li );

	children[ 0 ] = k6;
	li = evt_test_mh_regf_write_li( hbin, &cur, children, 1 );
	byte_stream_copy_from_uint32_little_endian( &( hbin[ k5 + 4 + 28 ] ), li );

	children[ 0 ] = k5;
	li = evt_test_mh_regf_write_li( hbin, &cur, children, 1 );
	byte_stream_copy_from_uint32_little_endian( &( hbin[ k4 + 4 + 28 ] ), li );

	children[ 0 ] = k4;
	li = evt_test_mh_regf_write_li( hbin, &cur, children, 1 );
	byte_stream_copy_from_uint32_little_endian( &( hbin[ k3 + 4 + 28 ] ), li );

	children[ 0 ] = k2;
	children[ 1 ] = k3;
	children[ 2 ] = k8;
	li = evt_test_mh_regf_write_li( hbin, &cur, children, 3 );
	byte_stream_copy_from_uint32_little_endian( &( hbin[ k1 + 4 + 28 ] ), li );

	children[ 0 ] = k1;
	li = evt_test_mh_regf_write_li( hbin, &cur, children, 1 );
	byte_stream_copy_from_uint32_little_endian( &( hbin[ k0 + 4 + 28 ] ), li );

	return( evt_test_mh_regf_finish_and_write( hive, cur, system_filename ) );
}

/* Tests message_handle end-to-end with synthetic hives and PE32 resource DLL
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_message_handle_end_to_end(
     void )
{
	uint8_t provider_guid[ 16 ] = {
		0x11, 0x11, 0x11, 0x11, 0x22, 0x22, 0x33, 0x33,
		0x44, 0x44, 0x55, 0x55, 0x55, 0x55, 0x55, 0x55 };

	const system_character_t *dll_name  = _SYSTEM_STRING( "evt_test_mh_res.dll" );
	const system_character_t *sw_hive   = _SYSTEM_STRING( "evt_test_mh_software.hive" );
	const system_character_t *sys_hive  = _SYSTEM_STRING( "evt_test_mh_system.hive" );
	libcerror_error_t *error            = NULL;
	message_handle_t *message_handle    = NULL;
	message_string_t *message_string    = NULL;
	resource_file_t *resource_file      = NULL;
	system_character_t *path_string     = NULL;
	system_character_t *value_string    = NULL;
	size_t path_string_size             = 0;
	size_t value_string_size            = 0;
	int result                          = 0;

	result = evt_test_mh_write_pe_dll(
	          "evt_test_mh_res.dll" );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = evt_test_mh_write_hives(
	          "evt_test_mh_software.hive",
	          "evt_test_mh_system.hive" );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test NULL error cases on setters and lifecycle
	 */
	result = message_handle_signal_abort( NULL, &error );
	EVT_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = message_handle_set_ascii_codepage( NULL, LIBEVT_CODEPAGE_WINDOWS_1252, &error );
	EVT_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = message_handle_set_preferred_language_identifier( NULL, 0x0409, &error );
	EVT_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = message_handle_set_software_registry_filename( NULL, sw_hive, &error );
	EVT_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = message_handle_set_system_registry_filename( NULL, sys_hive, &error );
	EVT_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = message_handle_set_registry_directory_name( NULL, _SYSTEM_STRING( "." ), &error );
	EVT_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = message_handle_set_resource_files_path( NULL, _SYSTEM_STRING( "." ), &error );
	EVT_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = message_handle_open_input( NULL, "System", &error );
	EVT_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	result = message_handle_close_input( NULL, &error );
	EVT_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	/* Initialize and configure message_handle
	 */
	result = message_handle_initialize(
	          &message_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = message_handle_set_ascii_codepage(
	          message_handle,
	          LIBEVT_CODEPAGE_WINDOWS_1252,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = message_handle_set_preferred_language_identifier(
	          message_handle,
	          0x00000409UL,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = message_handle_set_registry_directory_name(
	          message_handle,
	          _SYSTEM_STRING( "." ),
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = message_handle_set_registry_directory_name(
	          message_handle,
	          _SYSTEM_STRING( "." ),
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = message_handle_set_software_registry_filename(
	          message_handle,
	          sw_hive,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = message_handle_set_software_registry_filename(
	          message_handle,
	          sw_hive,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = message_handle_set_system_registry_filename(
	          message_handle,
	          sys_hive,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = message_handle_set_system_registry_filename(
	          message_handle,
	          sys_hive,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = message_handle_set_resource_files_path(
	          message_handle,
	          _SYSTEM_STRING( "." ),
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	/* Open SOFTWARE and SYSTEM hives via open_input
	 */
	result = message_handle_open_input(
	          message_handle,
	          "System",
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	EVT_TEST_ASSERT_IS_NULL( "error", error );

	/* Test signal_abort while open
	 */
	result = message_handle_signal_abort(
	          message_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	/* Test get_value_by_event_source (hit and miss)
	 */
	result = message_handle_get_value_by_event_source(
	          message_handle,
	          _SYSTEM_STRING( "LoadPerf" ),
	          8,
	          _SYSTEM_STRING( "EventMessageFile" ),
	          16,
	          &value_string,
	          &value_string_size,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	EVT_TEST_ASSERT_IS_NOT_NULL( "value_string", value_string );

	memory_free( value_string );
	value_string      = NULL;
	value_string_size = 0;

	result = message_handle_get_value_by_event_source(
	          message_handle,
	          _SYSTEM_STRING( "MissingSource" ),
	          13,
	          _SYSTEM_STRING( "EventMessageFile" ),
	          16,
	          &value_string,
	          &value_string_size,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT( "result", result, 0 );

	/* Test get_value_by_provider_identifier (hit and miss)
	 */
	result = message_handle_get_value_by_provider_identifier(
	          message_handle,
	          _SYSTEM_STRING( "{11111111-2222-3333-4444-555555555555}" ),
	          38,
	          _SYSTEM_STRING( "MessageFileName" ),
	          15,
	          &value_string,
	          &value_string_size,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	EVT_TEST_ASSERT_IS_NOT_NULL( "value_string", value_string );

	memory_free( value_string );
	value_string      = NULL;
	value_string_size = 0;

	/* Test get_resource_file_path with relative, case-insensitive, %SystemRoot%, %WinDir%, C:\Windows\
	 */
	result = message_handle_get_resource_file_path(
	          message_handle,
	          _SYSTEM_STRING( "EVT_TEST_MH_RES.DLL" ),
	          19,
	          NULL,
	          0,
	          &path_string,
	          &path_string_size,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	EVT_TEST_ASSERT_IS_NOT_NULL( "path_string", path_string );

	memory_free( path_string );
	path_string      = NULL;
	path_string_size = 0;

	result = message_handle_get_resource_file_path(
	          message_handle,
	          _SYSTEM_STRING( "%SystemRoot%\\evt_test_mh_res.dll" ),
	          32,
	          NULL,
	          0,
	          &path_string,
	          &path_string_size,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT( "result", result, 0 );

	if( path_string != NULL )
	{
		memory_free( path_string );
		path_string      = NULL;
		path_string_size = 0;
	}
	result = message_handle_get_resource_file_path(
	          message_handle,
	          _SYSTEM_STRING( "%WinDir%\\evt_test_mh_res.dll" ),
	          28,
	          _SYSTEM_STRING( "en-US" ),
	          5,
	          &path_string,
	          &path_string_size,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT( "result", result, 0 );

	if( path_string != NULL )
	{
		memory_free( path_string );
		path_string      = NULL;
		path_string_size = 0;
	}
	result = message_handle_get_resource_file_path(
	          message_handle,
	          _SYSTEM_STRING( "C:\\Windows\\evt_test_mh_res.dll" ),
	          30,
	          NULL,
	          0,
	          &path_string,
	          &path_string_size,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT( "result", result, 0 );

	if( path_string != NULL )
	{
		memory_free( path_string );
		path_string      = NULL;
		path_string_size = 0;
	}

	/* Test get_resource_file (cache miss then cache hit)
	 */
	result = message_handle_get_resource_file(
	          message_handle,
	          dll_name,
	          19,
	          dll_name,
	          &resource_file,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	EVT_TEST_ASSERT_IS_NOT_NULL( "resource_file", resource_file );

	resource_file = NULL;

	result = message_handle_get_resource_file_from_cache(
	          message_handle,
	          dll_name,
	          19,
	          &resource_file,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	EVT_TEST_ASSERT_IS_NOT_NULL( "resource_file", resource_file );

	resource_file = NULL;

	/* Test get_mui_resource_file (cache miss then cache hit)
	 */
	result = message_handle_get_mui_resource_file(
	          message_handle,
	          dll_name,
	          19,
	          dll_name,
	          &resource_file,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	EVT_TEST_ASSERT_IS_NOT_NULL( "resource_file", resource_file );

	resource_file = NULL;

	result = message_handle_get_mui_resource_file_from_cache(
	          message_handle,
	          dll_name,
	          19,
	          &resource_file,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	EVT_TEST_ASSERT_IS_NOT_NULL( "resource_file", resource_file );

	resource_file = NULL;

	/* Test get_message_string_from_resource_file and get_message_string (with semicolon list)
	 */
	result = message_handle_get_message_string_from_resource_file(
	          message_handle,
	          dll_name,
	          19,
	          0x400003e8UL,
	          &message_string,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	EVT_TEST_ASSERT_IS_NOT_NULL( "message_string", message_string );

	message_string = NULL;

	result = message_handle_get_message_string(
	          message_handle,
	          _SYSTEM_STRING( "missing.dll;evt_test_mh_res.dll" ),
	          31,
	          0x00000001UL,
	          &message_string,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	EVT_TEST_ASSERT_IS_NOT_NULL( "message_string", message_string );

	message_string = NULL;

	/* Test get_resource_file_by_provider_identifier
	 */
	result = message_handle_get_resource_file_by_provider_identifier(
	          message_handle,
	          _SYSTEM_STRING( "missing.dll;evt_test_mh_res.dll" ),
	          31,
	          provider_guid,
	          16,
	          &resource_file,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	EVT_TEST_ASSERT_IS_NOT_NULL( "resource_file", resource_file );

	resource_file = NULL;

	/* Close and free
	 */
	result = message_handle_close_input(
	          message_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT( "result", result, 0 );

	result = message_handle_free(
	          &message_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	remove( "evt_test_mh_res.dll" );
	remove( "evt_test_mh_software.hive" );
	remove( "evt_test_mh_system.hive" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( path_string != NULL )
	{
		memory_free(
		 path_string );
	}
	if( value_string != NULL )
	{
		memory_free(
		 value_string );
	}
	if( message_handle != NULL )
	{
		message_handle_free(
		 &message_handle,
		 NULL );
	}
	remove( "evt_test_mh_res.dll" );
	remove( "evt_test_mh_software.hive" );
	remove( "evt_test_mh_system.hive" );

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
	 "message_handle_initialize",
	 evt_test_tools_message_handle_initialize );

	EVT_TEST_RUN(
	 "message_handle_free",
	 evt_test_tools_message_handle_free );

	EVT_TEST_RUN(
	 "message_handle_get_value_by_provider_identifier",
	 evt_test_tools_message_handle_get_value_by_provider_identifier );

	EVT_TEST_RUN(
	 "message_handle_get_resource_file_path",
	 evt_test_tools_message_handle_get_resource_file_path );

	EVT_TEST_RUN(
	 "message_handle_get_resource_file",
	 evt_test_tools_message_handle_get_resource_file );

	EVT_TEST_RUN(
	 "message_handle_get_resource_file_from_cache",
	 evt_test_tools_message_handle_get_resource_file_from_cache );

	EVT_TEST_RUN(
	 "message_handle_get_mui_resource_file",
	 evt_test_tools_message_handle_get_mui_resource_file );

	EVT_TEST_RUN(
	 "message_handle_get_mui_resource_file_from_cache",
	 evt_test_tools_message_handle_get_mui_resource_file_from_cache );

	EVT_TEST_RUN(
	 "message_handle_get_message_string_from_resource_file",
	 evt_test_tools_message_handle_get_message_string_from_resource_file );

	EVT_TEST_RUN(
	 "message_handle_get_message_string",
	 evt_test_tools_message_handle_get_message_string );

	EVT_TEST_RUN(
	 "message_handle_get_resource_file_by_provider_identifier",
	 evt_test_tools_message_handle_get_resource_file_by_provider_identifier );

	EVT_TEST_RUN(
	 "message_handle_end_to_end",
	 evt_test_tools_message_handle_end_to_end );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

