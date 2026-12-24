/*
 * Tools message_string type test program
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
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "evt_test_libcerror.h"
#include "evt_test_macros.h"
#include "evt_test_memory.h"
#include "evt_test_unused.h"

#include "../evttools/message_string.h"

/* Tests the message_string_initialize function
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_message_string_initialize(
     void )
{
	libcerror_error_t *error         = NULL;
	message_string_t *message_string = NULL;
	int result                       = 0;

#if defined( HAVE_EVT_TEST_MEMORY )
	int number_of_malloc_fail_tests  = 1;
	int number_of_memset_fail_tests  = 1;
	int test_number                  = 0;
#endif

	/* Test regular cases
	 */
	result = message_string_initialize(
	          &message_string,
	          1,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "message_string",
	 message_string );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_string_free(
	          &message_string,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "message_string",
	 message_string );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = message_string_initialize(
	          NULL,
	          1,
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

	message_string = (message_string_t *) 0x12345678UL;

	result = message_string_initialize(
	          &message_string,
	          1,
	          &error );

	message_string = NULL;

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
		/* Test message_string_initialize with malloc failing
		 */
		evt_test_malloc_attempts_before_fail = test_number;

		result = message_string_initialize(
		          &message_string,
		          1,
		          &error );

		if( evt_test_malloc_attempts_before_fail != -1 )
		{
			evt_test_malloc_attempts_before_fail = -1;

			if( message_string != NULL )
			{
				message_string_free(
				 &message_string,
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
			 "message_string",
			 message_string );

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
		/* Test message_string_initialize with memset failing
		 */
		evt_test_memset_attempts_before_fail = test_number;

		result = message_string_initialize(
		          &message_string,
		          1,
		          &error );

		if( evt_test_memset_attempts_before_fail != -1 )
		{
			evt_test_memset_attempts_before_fail = -1;

			if( message_string != NULL )
			{
				message_string_free(
				 &message_string,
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
			 "message_string",
			 message_string );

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
	if( message_string != NULL )
	{
		message_string_free(
		 &message_string,
		 NULL );
	}
	return( 0 );
}

/* Tests the message_string_free function
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_message_string_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = message_string_free(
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

/* Tests the message_string_get_from_message_table_resource function
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_message_string_get_from_message_table_resource(
      void )
{
	uint8_t message_table_data[ 40 ] = {
		/* Number of blocks = 1
		 */
		0x01, 0x00, 0x00, 0x00,
		/* Block: low_id = 1, high_id = 1, offset = 16
		 */
		0x01, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00,
		/* Entry: length = 24, flags = 1 (UTF-16), string = "Test\r\n\0" + padding
		 */
		0x18, 0x00, 0x01, 0x00,
		0x54, 0x00, 0x65, 0x00, 0x73, 0x00, 0x74, 0x00,
		0x0d, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00 };

	libcerror_error_t *error                                = NULL;
	libwrc_message_table_resource_t *message_table_resource = NULL;
	message_string_t *message_string                        = NULL;
	int result                                              = 0;

	/* Test error cases
	 */
	result = message_string_get_from_message_table_resource(
	          NULL,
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

	result = message_string_initialize(
	          &message_string,
	          1,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "message_string",
	 message_string );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_string_get_from_message_table_resource(
	          message_string,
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

	/* Test regular cases with empty message table
	 */
	result = libwrc_message_table_resource_initialize(
	          &message_table_resource,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "message_table_resource",
	 message_table_resource );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_string_get_from_message_table_resource(
	          message_string,
	          message_table_resource,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases with populated message table
	 */
	result = libwrc_message_table_resource_read(
	          message_table_resource,
	          message_table_data,
	          sizeof( message_table_data ),
	          LIBWRC_CODEPAGE_WINDOWS_1252,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_EVT_TEST_MEMORY )

	/* Test malloc failure in message_string_get_from_message_table_resource
	 */
	evt_test_malloc_attempts_before_fail = 0;

	result = message_string_get_from_message_table_resource(
	          message_string,
	          message_table_resource,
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
#endif /* defined( HAVE_EVT_TEST_MEMORY ) */

	result = message_string_get_from_message_table_resource(
	          message_string,
	          message_table_resource,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "message_string->string",
	 message_string->string );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error case when string is already set
	 */
	result = message_string_get_from_message_table_resource(
	          message_string,
	          message_table_resource,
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

	result = message_string_free(
	          &message_string,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "message_string",
	 message_string );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libwrc_message_table_resource_free(
	          &message_table_resource,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "message_table_resource",
	 message_table_resource );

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
	if( message_table_resource != NULL )
	{
		libwrc_message_table_resource_free(
		 &message_table_resource,
		 NULL );
	}
	if( message_string != NULL )
	{
		message_string_free(
		 &message_string,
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
	 "message_string_initialize",
	 evt_test_tools_message_string_initialize );

	EVT_TEST_RUN(
	 "message_string_free",
	 evt_test_tools_message_string_free );

	EVT_TEST_RUN(
	 "message_string_get_from_message_table_resource",
	 evt_test_tools_message_string_get_from_message_table_resource );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

