/*
 * Tools resource_file type test program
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
#include <system_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "evt_test_libcerror.h"
#include "evt_test_macros.h"
#include "evt_test_memory.h"
#include "evt_test_unused.h"

#include "../evttools/resource_file.h"

/* Tests the resource_file_initialize function
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_resource_file_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	resource_file_t *resource_file  = NULL;
	int result                      = 0;

#if defined( HAVE_EVT_TEST_MEMORY )
	int number_of_malloc_fail_tests = 8;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = resource_file_initialize(
	          &resource_file,
	          0x00000409UL,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "resource_file",
	 resource_file );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = resource_file_free(
	          &resource_file,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "resource_file",
	 resource_file );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = resource_file_initialize(
	          NULL,
	          0x00000409UL,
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

	resource_file = (resource_file_t *) 0x12345678UL;

	result = resource_file_initialize(
	          &resource_file,
	          0x00000409UL,
	          &error );

	resource_file = NULL;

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
		/* Test resource_file_initialize with malloc failing
		 */
		evt_test_malloc_attempts_before_fail = test_number;

		result = resource_file_initialize(
		          &resource_file,
		          0x00000409UL,
		          &error );

		if( evt_test_malloc_attempts_before_fail != -1 )
		{
			evt_test_malloc_attempts_before_fail = -1;

			if( resource_file != NULL )
			{
				resource_file_free(
				 &resource_file,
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
			 "resource_file",
			 resource_file );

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
		/* Test resource_file_initialize with memset failing
		 */
		evt_test_memset_attempts_before_fail = test_number;

		result = resource_file_initialize(
		          &resource_file,
		          0x00000409UL,
		          &error );

		if( evt_test_memset_attempts_before_fail != -1 )
		{
			evt_test_memset_attempts_before_fail = -1;

			if( resource_file != NULL )
			{
				resource_file_free(
				 &resource_file,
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
			 "resource_file",
			 resource_file );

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
	if( resource_file != NULL )
	{
		resource_file_free(
		 &resource_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the resource_file_free function
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_resource_file_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = resource_file_free(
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

/* Tests the resource_file_open function
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_resource_file_open(
      void )
{
	libcerror_error_t *error         = NULL;
	resource_file_t *resource_file   = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = resource_file_open(
	          NULL,
	          _SYSTEM_STRING( "no-such-file.exe" ),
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

	result = resource_file_initialize(
	          &resource_file,
	          0x00000409UL,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "resource_file",
	 resource_file );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = resource_file_open(
	          resource_file,
	          _SYSTEM_STRING( "no-such-file.exe" ),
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

	result = resource_file_free(
	          &resource_file,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "resource_file",
	 resource_file );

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
	return( 0 );
}

/* Tests the resource_file_close function
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_resource_file_close(
      void )
{
	libcerror_error_t *error         = NULL;
	resource_file_t *resource_file   = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = resource_file_close(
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
	result = resource_file_initialize(
	          &resource_file,
	          0x00000409UL,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "resource_file",
	 resource_file );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = resource_file_close(
	          resource_file,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = resource_file_free(
	          &resource_file,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "resource_file",
	 resource_file );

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
	return( 0 );
}

/* Tests the resource_file_set_name function
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_resource_file_set_name(
      void )
{
	libcerror_error_t *error         = NULL;
	resource_file_t *resource_file   = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = resource_file_set_name(
	          NULL,
	          _SYSTEM_STRING( "test" ),
	          4,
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

	result = resource_file_initialize(
	          &resource_file,
	          0x00000409UL,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "resource_file",
	 resource_file );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = resource_file_set_name(
	          resource_file,
	          NULL,
	          0,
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

	result = resource_file_set_name(
	          resource_file,
	          _SYSTEM_STRING( "test" ),
	          (size_t) -1,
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
	result = resource_file_set_name(
	          resource_file,
	          _SYSTEM_STRING( "test" ),
	          4,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = resource_file_set_name(
	          resource_file,
	          _SYSTEM_STRING( "test 2" ),
	          6,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = resource_file_free(
	          &resource_file,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "resource_file",
	 resource_file );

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
	return( 0 );
}

/* Tests the resource_file_get_message_table_resource function
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_resource_file_get_message_table_resource(
      void )
{
	libcerror_error_t *error                                = NULL;
	libwrc_message_table_resource_t *message_table_resource = NULL;
	resource_file_t *resource_file                          = NULL;
	int result                                              = 0;

	/* Test error cases
	 */
	result = resource_file_get_message_table_resource(
	          NULL,
	          &message_table_resource,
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

	result = resource_file_initialize(
	          &resource_file,
	          0x00000409UL,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "resource_file",
	 resource_file );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = resource_file_get_message_table_resource(
	          resource_file,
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

	result = resource_file_get_message_table_resource(
	          resource_file,
	          &message_table_resource,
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

	result = resource_file_free(
	          &resource_file,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "resource_file",
	 resource_file );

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
	if( resource_file != NULL )
	{
		resource_file_free(
		 &resource_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the resource_file_get_message_string_from_cache function
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_resource_file_get_message_string_from_cache(
      void )
{
	libcerror_error_t *error         = NULL;
	message_string_t *message_string = NULL;
	resource_file_t *resource_file   = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = resource_file_get_message_string_from_cache(
	          NULL,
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

	result = resource_file_initialize(
	          &resource_file,
	          0x00000409UL,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "resource_file",
	 resource_file );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = resource_file_get_message_string_from_cache(
	          resource_file,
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

	/* Test regular cases
	 */
	result = resource_file_get_message_string_from_cache(
	          resource_file,
	          0x00000001UL,
	          &message_string,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVT_TEST_ASSERT_IS_NULL(
	 "message_string",
	 message_string );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = resource_file_free(
	          &resource_file,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "resource_file",
	 resource_file );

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
	if( resource_file != NULL )
	{
		resource_file_free(
		 &resource_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the resource_file_get_message_string function
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_resource_file_get_message_string(
      void )
{
	libcerror_error_t *error           = NULL;
	message_string_t *message_string   = NULL;
	resource_file_t *resource_file     = NULL;
	int result                         = 0;

	/* Test error cases
	 */
	result = resource_file_get_message_string(
	          NULL,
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

	result = resource_file_initialize(
	          &resource_file,
	          0x00000409UL,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "resource_file",
	 resource_file );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = resource_file_get_message_string(
	          resource_file,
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

	result = resource_file_get_message_string(
	          resource_file,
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

	result = resource_file_free(
	          &resource_file,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "resource_file",
	 resource_file );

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
	if( resource_file != NULL )
	{
		resource_file_free(
		 &resource_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the resource_file_get_mui_resource function
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_resource_file_get_mui_resource(
      void )
{
	libcerror_error_t *error            = NULL;
	libwrc_mui_resource_t *mui_resource = NULL;
	resource_file_t *resource_file      = NULL;
	int result                          = 0;

	/* Test error cases
	 */
	result = resource_file_get_mui_resource(
	          NULL,
	          &mui_resource,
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

	result = resource_file_initialize(
	          &resource_file,
	          0x00000409UL,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "resource_file",
	 resource_file );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = resource_file_get_mui_resource(
	          resource_file,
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

	result = resource_file_get_mui_resource(
	          resource_file,
	          &mui_resource,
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

	result = resource_file_free(
	          &resource_file,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "resource_file",
	 resource_file );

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
	if( mui_resource != NULL )
	{
		libwrc_mui_resource_free(
		 &mui_resource,
		 NULL );
	}
	if( resource_file != NULL )
	{
		resource_file_free(
		 &resource_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the resource_file_get_mui_file_type function
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_resource_file_get_mui_file_type(
      void )
{
	libcerror_error_t *error       = NULL;
	resource_file_t *resource_file = NULL;
	uint32_t file_type             = 0;
	int result                     = 0;

	/* Test error cases
	 */
	result = resource_file_get_mui_file_type(
	          NULL,
	          &file_type,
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

	result = resource_file_initialize(
	          &resource_file,
	          0x00000409UL,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "resource_file",
	 resource_file );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = resource_file_get_mui_file_type(
	          resource_file,
	          &file_type,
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

	result = resource_file_free(
	          &resource_file,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "resource_file",
	 resource_file );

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
	return( 0 );
}

/* Tests the resource_file_get_wevt_manifest function
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_resource_file_get_wevt_manifest(
      void )
{
	libcerror_error_t *error           = NULL;
	libfwevt_manifest_t *wevt_manifest = NULL;
	resource_file_t *resource_file     = NULL;
	int result                         = 0;

	/* Test error cases
	 */
	result = resource_file_get_wevt_manifest(
	          NULL,
	          &wevt_manifest,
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

	result = resource_file_initialize(
	          &resource_file,
	          0x00000409UL,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "resource_file",
	 resource_file );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = resource_file_get_wevt_manifest(
	          resource_file,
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

	result = resource_file_get_wevt_manifest(
	          resource_file,
	          &wevt_manifest,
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

	result = resource_file_free(
	          &resource_file,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "resource_file",
	 resource_file );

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
	if( wevt_manifest != NULL )
	{
		libfwevt_manifest_free(
		 &wevt_manifest,
		 NULL );
	}
	if( resource_file != NULL )
	{
		resource_file_free(
		 &resource_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the resource_file_get_provider function
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_resource_file_get_provider(
      void )
{
	libcerror_error_t *error        = NULL;
	libfwevt_provider_t *provider   = NULL;
	resource_file_t *resource_file  = NULL;
	int result                      = 0;

	/* Test error cases
	 */
	result = resource_file_get_provider(
	          NULL,
	          NULL,
	          0,
	          &provider,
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

	result = resource_file_initialize(
	          &resource_file,
	          0x00000409UL,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "resource_file",
	 resource_file );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = resource_file_get_provider(
	          resource_file,
	          NULL,
	          0,
	          &provider,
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

	result = resource_file_free(
	          &resource_file,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "resource_file",
	 resource_file );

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
	if( provider != NULL )
	{
		libfwevt_provider_free(
		 &provider,
		 NULL );
	}
	if( resource_file != NULL )
	{
		resource_file_free(
		 &resource_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the resource_file_get_event function
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_resource_file_get_event(
      void )
{
	libcerror_error_t *error        = NULL;
	libfwevt_provider_t *provider   = NULL;
	libfwevt_event_t *event         = NULL;
	resource_file_t *resource_file  = NULL;
	int result                      = 0;

	/* Test error cases
	 */
	result = resource_file_get_event(
	          NULL,
	          NULL,
	          0,
	          0x00000001UL,
	          &provider,
	          &event,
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

	result = resource_file_initialize(
	          &resource_file,
	          0x00000409UL,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "resource_file",
	 resource_file );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = resource_file_get_event(
	          resource_file,
	          NULL,
	          0,
	          0x00000001UL,
	          &provider,
	          &event,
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

	result = resource_file_free(
	          &resource_file,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "resource_file",
	 resource_file );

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
	if( provider != NULL )
	{
		libfwevt_provider_free(
		 &provider,
		 NULL );
	}
	if( event != NULL )
	{
		libfwevt_event_free(
		 &event,
		 NULL );
	}
	if( resource_file != NULL )
	{
		resource_file_free(
		 &resource_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the resource_file_get_template_definition function
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_resource_file_get_template_definition(
      void )
{
	libcerror_error_t *error                 = NULL;
	libfwevt_provider_t *provider            = NULL;
	libfwevt_event_t *event                  = NULL;
	libfwevt_template_t *template_definition = NULL;
	resource_file_t *resource_file           = NULL;
	int result                               = 0;

	/* Test error cases
	 */
	result = resource_file_get_template_definition(
	          NULL,
	          NULL,
	          0,
	          0x00000001UL,
	          &provider,
	          &event,
	          &template_definition,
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

	result = resource_file_initialize(
	          &resource_file,
	          0x00000409UL,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "resource_file",
	 resource_file );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = resource_file_get_template_definition(
	          resource_file,
	          NULL,
	          0,
	          0x00000001UL,
	          &provider,
	          &event,
	          &template_definition,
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

	result = resource_file_free(
	          &resource_file,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "resource_file",
	 resource_file );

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
	if( provider != NULL )
	{
		libfwevt_provider_free(
		 &provider,
		 NULL );
	}
	if( event != NULL )
	{
		libfwevt_event_free(
		 &event,
		 NULL );
	}
	if( template_definition != NULL )
	{
		libfwevt_template_free(
		 &template_definition,
		 NULL );
	}
	if( resource_file != NULL )
	{
		resource_file_free(
		 &resource_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the resource_file_get_event_message_identifier function
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_resource_file_get_event_message_identifier(
      void )
{
	libcerror_error_t *error        = NULL;
	resource_file_t *resource_file  = NULL;
	uint32_t message_identifier     = 0;
	int result                      = 0;

	/* Test error cases
	 */
	result = resource_file_get_event_message_identifier(
	          NULL,
	          NULL,
	          0,
	          0x00000001UL,
	          &message_identifier,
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

	result = resource_file_initialize(
	          &resource_file,
	          0x00000409UL,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "resource_file",
	 resource_file );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = resource_file_get_event_message_identifier(
	          resource_file,
	          NULL,
	          0,
	          0x00000001UL,
	          &message_identifier,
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

	result = resource_file_free(
	          &resource_file,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "resource_file",
	 resource_file );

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
	return( 0 );
}

/* Writes a minimal synthetic PE32 DLL with .rsrc containing RT_MESSAGETABLE, MUI, and WEVT_TEMPLATE
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_resource_file_write_pe_dll(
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
	uint8_t *rsrc     = NULL;
	uint8_t *mui      = NULL;
	uint8_t *wevt     = NULL;

	if( memory_set(
	     pe_data,
	     0,
	     sizeof( pe_data ) ) == NULL )
	{
		return( 0 );
	}
	/* DOS header
	 */
	pe_data[ 0 ] = 'M';
	pe_data[ 1 ] = 'Z';
	byte_stream_copy_from_uint16_little_endian( &( pe_data[ 0x18 ] ), 0x0040 );
	byte_stream_copy_from_uint32_little_endian( &( pe_data[ 0x3c ] ), 0x00000080UL );

	/* PE signature and COFF header
	 */
	pe_data[ 0x80 ] = 'P';
	pe_data[ 0x81 ] = 'E';
	byte_stream_copy_from_uint16_little_endian( &( pe_data[ 0x84 ] ), 0x014c );
	byte_stream_copy_from_uint16_little_endian( &( pe_data[ 0x86 ] ), 1 );
	byte_stream_copy_from_uint16_little_endian( &( pe_data[ 0x94 ] ), 224 );
	byte_stream_copy_from_uint16_little_endian( &( pe_data[ 0x96 ] ), 0x2102 );

	/* PE32 optional header
	 */
	byte_stream_copy_from_uint16_little_endian( &( pe_data[ 0x98 ] ), 0x010b );
	byte_stream_copy_from_uint32_little_endian( &( pe_data[ 0xb4 ] ), 0x10000000UL );
	byte_stream_copy_from_uint32_little_endian( &( pe_data[ 0xb8 ] ), 0x00001000UL );
	byte_stream_copy_from_uint32_little_endian( &( pe_data[ 0xbc ] ), 0x00000200UL );
	byte_stream_copy_from_uint32_little_endian( &( pe_data[ 0xd0 ] ), 0x00002000UL );
	byte_stream_copy_from_uint32_little_endian( &( pe_data[ 0xd4 ] ), 0x00000200UL );
	byte_stream_copy_from_uint32_little_endian( &( pe_data[ 0xf4 ] ), 16 );
	byte_stream_copy_from_uint32_little_endian( &( pe_data[ 0x108 ] ), 0x00001000UL );
	byte_stream_copy_from_uint32_little_endian( &( pe_data[ 0x10c ] ), 0x00000400UL );

	/* .rsrc section header at 0x178
	 */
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

	/* .rsrc section data at 0x200
	 */
	rsrc = &( pe_data[ 0x200 ] );

	/* Root directory: 2 named (MUI, WEVT_TEMPLATE), 1 unnamed (11 = RT_MESSAGETABLE)
	 */
	byte_stream_copy_from_uint16_little_endian( &( rsrc[ 12 ] ), 2 );
	byte_stream_copy_from_uint16_little_endian( &( rsrc[ 14 ] ), 1 );
	byte_stream_copy_from_uint32_little_endian( &( rsrc[ 16 ] ), 0x80000000UL | 232 );
	byte_stream_copy_from_uint32_little_endian( &( rsrc[ 20 ] ), 0x80000000UL | 40 );
	byte_stream_copy_from_uint32_little_endian( &( rsrc[ 24 ] ), 0x80000000UL | 240 );
	byte_stream_copy_from_uint32_little_endian( &( rsrc[ 28 ] ), 0x80000000UL | 64 );
	byte_stream_copy_from_uint32_little_endian( &( rsrc[ 32 ] ), 11 );
	byte_stream_copy_from_uint32_little_endian( &( rsrc[ 36 ] ), 0x80000000UL | 88 );

	/* Level-2 directories (id=1)
	 */
	byte_stream_copy_from_uint16_little_endian( &( rsrc[ 40 + 14 ] ), 1 );
	byte_stream_copy_from_uint32_little_endian( &( rsrc[ 40 + 16 ] ), 1 );
	byte_stream_copy_from_uint32_little_endian( &( rsrc[ 40 + 20 ] ), 0x80000000UL | 112 );

	byte_stream_copy_from_uint16_little_endian( &( rsrc[ 64 + 14 ] ), 1 );
	byte_stream_copy_from_uint32_little_endian( &( rsrc[ 64 + 16 ] ), 1 );
	byte_stream_copy_from_uint32_little_endian( &( rsrc[ 64 + 20 ] ), 0x80000000UL | 136 );

	byte_stream_copy_from_uint16_little_endian( &( rsrc[ 88 + 14 ] ), 1 );
	byte_stream_copy_from_uint32_little_endian( &( rsrc[ 88 + 16 ] ), 1 );
	byte_stream_copy_from_uint32_little_endian( &( rsrc[ 88 + 20 ] ), 0x80000000UL | 160 );

	/* Level-3 directories (lang=0x0409)
	 */
	byte_stream_copy_from_uint16_little_endian( &( rsrc[ 112 + 14 ] ), 1 );
	byte_stream_copy_from_uint32_little_endian( &( rsrc[ 112 + 16 ] ), 0x0409 );
	byte_stream_copy_from_uint32_little_endian( &( rsrc[ 112 + 20 ] ), 184 );

	byte_stream_copy_from_uint16_little_endian( &( rsrc[ 136 + 14 ] ), 1 );
	byte_stream_copy_from_uint32_little_endian( &( rsrc[ 136 + 16 ] ), 0x0409 );
	byte_stream_copy_from_uint32_little_endian( &( rsrc[ 136 + 20 ] ), 200 );

	byte_stream_copy_from_uint16_little_endian( &( rsrc[ 160 + 14 ] ), 1 );
	byte_stream_copy_from_uint32_little_endian( &( rsrc[ 160 + 16 ] ), 0x0409 );
	byte_stream_copy_from_uint32_little_endian( &( rsrc[ 160 + 20 ] ), 216 );

	/* Data descriptors (VA = 0x1000 + offset, size)
	 */
	byte_stream_copy_from_uint32_little_endian( &( rsrc[ 184 ] ), 0x1000 + 268 );
	byte_stream_copy_from_uint32_little_endian( &( rsrc[ 188 ] ), 132 );

	byte_stream_copy_from_uint32_little_endian( &( rsrc[ 200 ] ), 0x1000 + 400 );
	byte_stream_copy_from_uint32_little_endian( &( rsrc[ 204 ] ), 188 );

	byte_stream_copy_from_uint32_little_endian( &( rsrc[ 216 ] ), 0x1000 + 588 );
	byte_stream_copy_from_uint32_little_endian( &( rsrc[ 220 ] ), 96 );

	/* Resource names
	 */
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
	/* MUI payload at offset 268 (132 bytes)
	 */
	mui = &( rsrc[ 268 ] );
	byte_stream_copy_from_uint32_little_endian( &( mui[ 0 ] ), 0xfecdfecdUL );
	byte_stream_copy_from_uint32_little_endian( &( mui[ 4 ] ), 132 );
	byte_stream_copy_from_uint32_little_endian( &( mui[ 8 ] ), 0x00010000UL );
	byte_stream_copy_from_uint32_little_endian( &( mui[ 16 ] ), 0x00000011UL );

	/* WEVT_TEMPLATE payload at offset 400 (188 bytes)
	 */
	wevt = &( rsrc[ 400 ] );
	if( memory_copy( &( wevt[ 0 ] ), "CRIM", 4 ) == NULL )
	{
		return( 0 );
	}
	byte_stream_copy_from_uint32_little_endian( &( wevt[ 4 ] ), 188 );
	byte_stream_copy_from_uint16_little_endian( &( wevt[ 8 ] ), 3 );
	byte_stream_copy_from_uint16_little_endian( &( wevt[ 10 ] ), 1 );
	byte_stream_copy_from_uint32_little_endian( &( wevt[ 12 ] ), 1 );
	if( memory_copy( &( wevt[ 16 ] ), guid, 16 ) == NULL )
	{
		return( 0 );
	}
	byte_stream_copy_from_uint32_little_endian( &( wevt[ 32 ] ), 36 );
	if( memory_copy( &( wevt[ 36 ] ), "WEVT", 4 ) == NULL )
	{
		return( 0 );
	}
	byte_stream_copy_from_uint32_little_endian( &( wevt[ 40 ] ), 152 );
	byte_stream_copy_from_uint32_little_endian( &( wevt[ 48 ] ), 2 );
	byte_stream_copy_from_uint32_little_endian( &( wevt[ 56 ] ), 72 );
	byte_stream_copy_from_uint32_little_endian( &( wevt[ 64 ] ), 136 );
	if( memory_copy( &( wevt[ 72 ] ), "EVNT", 4 ) == NULL )
	{
		return( 0 );
	}
	byte_stream_copy_from_uint32_little_endian( &( wevt[ 76 ] ), 64 );
	byte_stream_copy_from_uint32_little_endian( &( wevt[ 80 ] ), 1 );
	byte_stream_copy_from_uint16_little_endian( &( wevt[ 88 ] ), 1000 );
	byte_stream_copy_from_uint32_little_endian( &( wevt[ 104 ] ), 0x400003e8UL );
	byte_stream_copy_from_uint32_little_endian( &( wevt[ 108 ] ), 148 );
	if( memory_copy( &( wevt[ 136 ] ), "TTBL", 4 ) == NULL )
	{
		return( 0 );
	}
	byte_stream_copy_from_uint32_little_endian( &( wevt[ 140 ] ), 52 );
	byte_stream_copy_from_uint32_little_endian( &( wevt[ 144 ] ), 1 );
	if( memory_copy( &( wevt[ 148 ] ), "TEMP", 4 ) == NULL )
	{
		return( 0 );
	}
	byte_stream_copy_from_uint32_little_endian( &( wevt[ 152 ] ), 40 );
	if( memory_copy( &( wevt[ 172 ] ), guid, 16 ) == NULL )
	{
		return( 0 );
	}
	/* RT_MESSAGETABLE payload at offset 588 (96 bytes)
	 */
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

/* Tests resource_file end-to-end with a synthetic PE32 resource DLL
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_resource_file_with_pe_dll(
     void )
{
	uint8_t provider_guid[ 16 ] = {
		0x11, 0x11, 0x11, 0x11, 0x22, 0x22, 0x33, 0x33,
		0x44, 0x44, 0x55, 0x55, 0x55, 0x55, 0x55, 0x55 };

	uint8_t unknown_guid[ 16 ] = {
		0xaa, 0xaa, 0xaa, 0xaa, 0xbb, 0xbb, 0xcc, 0xcc,
		0xdd, 0xdd, 0xee, 0xee, 0xee, 0xee, 0xee, 0xee };

	const system_character_t *dll_filename = _SYSTEM_STRING( "evt_test_resource_file.dll" );
	libcerror_error_t *error               = NULL;
	libfwevt_event_t *event                = NULL;
	libfwevt_provider_t *provider          = NULL;
	libfwevt_template_t *template_def      = NULL;
	message_string_t *message_string       = NULL;
	resource_file_t *resource_file         = NULL;
	uint32_t file_type                     = 0;
	uint32_t message_identifier            = 0;
	int result                             = 0;

	result = evt_test_tools_resource_file_write_pe_dll(
	          "evt_test_resource_file.dll" );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test with non-matching preferred language 0x0407 (returns 0)
	 */
	result = resource_file_initialize(
	          &resource_file,
	          0x00000407UL,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = resource_file_open(
	          resource_file,
	          dll_filename,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = resource_file_get_message_string(
	          resource_file,
	          0x400003e8UL,
	          &message_string,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = resource_file_get_mui_file_type(
	          resource_file,
	          &file_type,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = resource_file_get_provider(
	          resource_file,
	          provider_guid,
	          16,
	          &provider,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = resource_file_close(
	          resource_file,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = resource_file_free(
	          &resource_file,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test with matching preferred language 0x0409
	 */
	result = resource_file_initialize(
	          &resource_file,
	          0x00000409UL,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = resource_file_set_name(
	          resource_file,
	          dll_filename,
	          26,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = resource_file_open(
	          resource_file,
	          dll_filename,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test opening already open resource file
	 */
	result = resource_file_open(
	          resource_file,
	          dll_filename,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test message string lookup (cache miss then cache hit, plus unknown ID)
	 */
	result = resource_file_get_message_string(
	          resource_file,
	          0x400003e8UL,
	          &message_string,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "message_string",
	 message_string );

	message_string = NULL;

	result = resource_file_get_message_string(
	          resource_file,
	          0x400003e8UL,
	          &message_string,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "message_string",
	 message_string );

	message_string = NULL;

	result = resource_file_get_message_string(
	          resource_file,
	          0x99999999UL,
	          &message_string,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test MUI resource and file type
	 */
	result = resource_file_get_mui_file_type(
	          resource_file,
	          &file_type,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_EQUAL_UINT32(
	 "file_type",
	 file_type,
	 (uint32_t) 0x00000011UL );

	/* Test WEVT manifest: provider, event, template definition, event message identifier
	 */
	result = resource_file_get_provider(
	          resource_file,
	          unknown_guid,
	          16,
	          &provider,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = resource_file_get_provider(
	          resource_file,
	          provider_guid,
	          16,
	          &provider,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "provider",
	 provider );

	libfwevt_provider_free(
	 &provider,
	 NULL );

	result = resource_file_get_event(
	          resource_file,
	          provider_guid,
	          16,
	          1000,
	          &provider,
	          &event,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	libfwevt_event_free(
	 &event,
	 NULL );
	libfwevt_provider_free(
	 &provider,
	 NULL );

	result = resource_file_get_template_definition(
	          resource_file,
	          provider_guid,
	          16,
	          1000,
	          &provider,
	          &event,
	          &template_def,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	libfwevt_template_free(
	 &template_def,
	 NULL );
	libfwevt_event_free(
	 &event,
	 NULL );
	libfwevt_provider_free(
	 &provider,
	 NULL );

	result = resource_file_get_event_message_identifier(
	          resource_file,
	          provider_guid,
	          16,
	          1000,
	          &message_identifier,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_EQUAL_UINT32(
	 "message_identifier",
	 message_identifier,
	 (uint32_t) 0x400003e8UL );

	/* Close and free resource file (exercises cleanup of all cached resources)
	 */
	result = resource_file_close(
	          resource_file,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = resource_file_free(
	          &resource_file,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	remove(
	 "evt_test_resource_file.dll" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( template_def != NULL )
	{
		libfwevt_template_free(
		 &template_def,
		 NULL );
	}
	if( event != NULL )
	{
		libfwevt_event_free(
		 &event,
		 NULL );
	}
	if( provider != NULL )
	{
		libfwevt_provider_free(
		 &provider,
		 NULL );
	}
	if( resource_file != NULL )
	{
		resource_file_free(
		 &resource_file,
		 NULL );
	}
	remove(
	 "evt_test_resource_file.dll" );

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
	 "resource_file_initialize",
	 evt_test_tools_resource_file_initialize );

	EVT_TEST_RUN(
	 "resource_file_free",
	 evt_test_tools_resource_file_free );

	EVT_TEST_RUN(
	 "resource_file_open",
	 evt_test_tools_resource_file_open );

	EVT_TEST_RUN(
	 "resource_file_close",
	 evt_test_tools_resource_file_close );

	EVT_TEST_RUN(
	 "resource_file_set_name",
	 evt_test_tools_resource_file_set_name );

	EVT_TEST_RUN(
	 "resource_file_get_message_table_resource",
	 evt_test_tools_resource_file_get_message_table_resource );

	EVT_TEST_RUN(
	 "resource_file_get_message_string_from_cache",
	 evt_test_tools_resource_file_get_message_string_from_cache );

	EVT_TEST_RUN(
	 "resource_file_get_message_string",
	 evt_test_tools_resource_file_get_message_string );

	EVT_TEST_RUN(
	 "resource_file_get_mui_resource",
	 evt_test_tools_resource_file_get_mui_resource );

	EVT_TEST_RUN(
	 "resource_file_get_mui_file_type",
	 evt_test_tools_resource_file_get_mui_file_type );

	EVT_TEST_RUN(
	 "resource_file_get_wevt_manifest",
	 evt_test_tools_resource_file_get_wevt_manifest );

	EVT_TEST_RUN(
	 "resource_file_get_provider",
	 evt_test_tools_resource_file_get_provider );

	EVT_TEST_RUN(
	 "resource_file_get_event",
	 evt_test_tools_resource_file_get_event );

	EVT_TEST_RUN(
	 "resource_file_get_template_definition",
	 evt_test_tools_resource_file_get_template_definition );

	EVT_TEST_RUN(
	 "resource_file_get_event_message_identifier",
	 evt_test_tools_resource_file_get_event_message_identifier );

	EVT_TEST_RUN(
	 "resource_file_with_pe_dll",
	 evt_test_tools_resource_file_with_pe_dll );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

