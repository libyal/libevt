/*
 * Library record_values type test program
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
#include "evt_test_libevt.h"
#include "evt_test_macros.h"
#include "evt_test_memory.h"
#include "evt_test_unused.h"

#include "../libevt/libevt_io_handle.h"
#include "../libevt/libevt_record_values.h"

/* Event record test data containing a complete record
 */
uint8_t evt_test_record_values_event_record_data1[ 144 ] = {
	0x90, 0x00, 0x00, 0x00, 0x4c, 0x66, 0x4c, 0x65, 0x01, 0x00, 0x00, 0x00, 0x79, 0x42, 0xdb, 0x4c,
	0x79, 0x42, 0xdb, 0x4c, 0xe8, 0x03, 0x00, 0x40, 0x04, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x68, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x68, 0x00, 0x00, 0x00,
	0x04, 0x00, 0x00, 0x00, 0x84, 0x00, 0x00, 0x00, 0x4c, 0x00, 0x6f, 0x00, 0x61, 0x00, 0x64, 0x00,
	0x50, 0x00, 0x65, 0x00, 0x72, 0x00, 0x66, 0x00, 0x00, 0x00, 0x57, 0x00, 0x4b, 0x00, 0x53, 0x00,
	0x2d, 0x00, 0x57, 0x00, 0x49, 0x00, 0x4e, 0x00, 0x58, 0x00, 0x50, 0x00, 0x33, 0x00, 0x32, 0x00,
	0x42, 0x00, 0x49, 0x00, 0x54, 0x00, 0x00, 0x00, 0x52, 0x00, 0x53, 0x00, 0x56, 0x00, 0x50, 0x00,
	0x00, 0x00, 0x51, 0x00, 0x6f, 0x00, 0x53, 0x00, 0x20, 0x00, 0x52, 0x00, 0x53, 0x00, 0x56, 0x00,
	0x50, 0x00, 0x00, 0x00, 0x0c, 0x14, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x90, 0x00, 0x00, 0x00 };

#if defined( __GNUC__ ) && !defined( LIBEVT_DLL_IMPORT )

/* Tests the libevt_record_values_initialize function
 * Returns 1 if successful or 0 if not
 */
int evt_test_record_values_initialize(
     void )
{
	libcerror_error_t *error              = NULL;
	libevt_record_values_t *record_values = NULL;
	int result                            = 0;

#if defined( HAVE_EVT_TEST_MEMORY )
	int number_of_malloc_fail_tests       = 1;
	int number_of_memset_fail_tests       = 1;
	int test_number                       = 0;
#endif

	/* Test regular cases
	 */
	result = libevt_record_values_initialize(
	          &record_values,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "record_values",
	 record_values );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevt_record_values_free(
	          &record_values,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "record_values",
	 record_values );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevt_record_values_initialize(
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

	record_values = (libevt_record_values_t *) 0x12345678UL;

	result = libevt_record_values_initialize(
	          &record_values,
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

	record_values = NULL;

#if defined( HAVE_EVT_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libevt_record_values_initialize with malloc failing
		 */
		evt_test_malloc_attempts_before_fail = test_number;

		result = libevt_record_values_initialize(
		          &record_values,
		          &error );

		if( evt_test_malloc_attempts_before_fail != -1 )
		{
			evt_test_malloc_attempts_before_fail = -1;

			if( record_values != NULL )
			{
				libevt_record_values_free(
				 &record_values,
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
			 "record_values",
			 record_values );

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
		/* Test libevt_record_values_initialize with memset failing
		 */
		evt_test_memset_attempts_before_fail = test_number;

		result = libevt_record_values_initialize(
		          &record_values,
		          &error );

		if( evt_test_memset_attempts_before_fail != -1 )
		{
			evt_test_memset_attempts_before_fail = -1;

			if( record_values != NULL )
			{
				libevt_record_values_free(
				 &record_values,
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
			 "record_values",
			 record_values );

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
	if( record_values != NULL )
	{
		libevt_record_values_free(
		 &record_values,
		 NULL );
	}
	return( 0 );
}

/* Tests the libevt_record_values_free function
 * Returns 1 if successful or 0 if not
 */
int evt_test_record_values_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libevt_record_values_free(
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

/* Tests the libevt_record_values_read_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int evt_test_record_values_read_file_io_handle(
     void )
{
	libcerror_error_t *error              = NULL;
	libevt_record_values_t *record_values = NULL;
	uint8_t has_wrapped                   = 0;
	int result                            = 0;

	/* Initialize test
	 */
	result = libevt_record_values_initialize(
	          &record_values,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "record_values",
	 record_values );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevt_record_values_read_file_io_handle(
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          &has_wrapped,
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

	result = libevt_record_values_read_file_io_handle(
	          record_values,
	          NULL,
	          NULL,
	          NULL,
	          &has_wrapped,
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

	/* Clean up
	 */
	result = libevt_record_values_free(
	          &record_values,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "record_values",
	 record_values );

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
	if( record_values != NULL )
	{
		libevt_record_values_free(
		 &record_values,
		 NULL );
	}
	return( 0 );
}

/* Tests the libevt_record_values_get_type function
 * Returns 1 if successful or 0 if not
 */
int evt_test_record_values_get_type(
     void )
{
	libcerror_error_t *error              = NULL;
	libevt_record_values_t *record_values = NULL;
	uint8_t type                          = 0;
	int result                            = 0;
	int type_is_set                       = 0;

	/* Initialize test
	 */
	result = libevt_record_values_initialize(
	          &record_values,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "record_values",
	 record_values );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libevt_record_values_get_type(
	          record_values,
	          &type,
	          &error );

	EVT_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	type_is_set = result;

	/* Test error cases
	 */
	result = libevt_record_values_get_type(
	          NULL,
	          &type,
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

	if( type_is_set != 0 )
	{
		result = libevt_record_values_get_type(
		          record_values,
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
	}
	/* Clean up
	 */
	result = libevt_record_values_free(
	          &record_values,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "record_values",
	 record_values );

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
	if( record_values != NULL )
	{
		libevt_record_values_free(
		 &record_values,
		 NULL );
	}
	return( 0 );
}

/* Tests the libevt_record_values_read_event function
 * Returns 1 if successful or 0 if not
 */
int evt_test_record_values_read_event(
     void )
{
	libcerror_error_t *error              = NULL;
	libevt_record_values_t *record_values = NULL;
	int result                            = 0;

	/* Event record test data containing a complete record
	 */
	uint8_t event_record_data[ 144 ] = {
		0x90, 0x00, 0x00, 0x00, 0x4c, 0x66, 0x4c, 0x65, 0x01, 0x00, 0x00, 0x00, 0x79, 0x42, 0xdb, 0x4c,
		0x79, 0x42, 0xdb, 0x4c, 0xe8, 0x03, 0x00, 0x40, 0x04, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x68, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x68, 0x00, 0x00, 0x00,
		0x04, 0x00, 0x00, 0x00, 0x84, 0x00, 0x00, 0x00, 0x4c, 0x00, 0x6f, 0x00, 0x61, 0x00, 0x64, 0x00,
		0x50, 0x00, 0x65, 0x00, 0x72, 0x00, 0x66, 0x00, 0x00, 0x00, 0x57, 0x00, 0x4b, 0x00, 0x53, 0x00,
		0x2d, 0x00, 0x57, 0x00, 0x49, 0x00, 0x4e, 0x00, 0x58, 0x00, 0x50, 0x00, 0x33, 0x00, 0x32, 0x00,
		0x42, 0x00, 0x49, 0x00, 0x54, 0x00, 0x00, 0x00, 0x52, 0x00, 0x53, 0x00, 0x56, 0x00, 0x50, 0x00,
		0x00, 0x00, 0x51, 0x00, 0x6f, 0x00, 0x53, 0x00, 0x20, 0x00, 0x52, 0x00, 0x53, 0x00, 0x56, 0x00,
		0x50, 0x00, 0x00, 0x00, 0x0c, 0x14, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x90, 0x00, 0x00, 0x00 };

	/* Initialize test
	 */
	result = libevt_record_values_initialize(
	          &record_values,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "record_values",
	 record_values );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevt_record_values_read_event(
	          NULL,
	          event_record_data,
	          sizeof( event_record_data ),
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

	result = libevt_record_values_read_event(
	          record_values,
	          NULL,
	          sizeof( event_record_data ),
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

	result = libevt_record_values_read_event(
	          record_values,
	          event_record_data,
	          8,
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

	/* Test regular case
	 */
	result = libevt_record_values_read_event(
	          record_values,
	          event_record_data,
	          sizeof( event_record_data ),
	          1,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = libevt_record_values_free(
	          &record_values,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "record_values",
	 record_values );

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
	if( record_values != NULL )
	{
		libevt_record_values_free(
		 &record_values,
		 NULL );
	}
	return( 0 );
}

/* Tests the libevt_record_values_read_element_data function
 * Returns 1 if successful or 0 if not
 */
int evt_test_record_values_read_element_data(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libevt_record_values_read_element_data(
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          0,
	          48,
	          144,
	          0,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libevt_record_values_get_offset function
 * Returns 1 if successful or 0 if not
 */
int evt_test_record_values_get_offset(
     void )
{
	libcerror_error_t *error              = NULL;
	libevt_record_values_t *record_values = NULL;
	off64_t offset                        = 0;
	int result                            = 0;

	/* Initialize test
	 */
	result = libevt_record_values_initialize(
	          &record_values,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "record_values",
	 record_values );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libevt_record_values_get_offset(
	          record_values,
	          &offset,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EVT_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (off64_t) 0 );

	/* Test error cases
	 */
	result = libevt_record_values_get_offset(
	          NULL,
	          &offset,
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

	result = libevt_record_values_get_offset(
	          record_values,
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

	/* Clean up
	 */
	result = libevt_record_values_free(
	          &record_values,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "record_values",
	 record_values );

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
	if( record_values != NULL )
	{
		libevt_record_values_free(
		 &record_values,
		 NULL );
	}
	return( 0 );
}


/* Tests the libevt_record_values_get_number function
 * Returns 1 if successful or 0 if not
 */
int evt_test_record_values_get_number(
     void )
{
	libcerror_error_t *error              = NULL;
	libevt_record_values_t *record_values = NULL;
	uint32_t number                       = 1;
	int result                            = 0;

	/* Initialize test
	 */
	result = libevt_record_values_initialize(
	          &record_values,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "record_values",
	 record_values );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Read event record data
	 */
	result = libevt_record_values_read_event(
	          record_values,
	          evt_test_record_values_event_record_data1,
	          sizeof( evt_test_record_values_event_record_data1 ),
	          0,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libevt_record_values_get_number(
	          record_values,
	          &number,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EVT_TEST_ASSERT_EQUAL_UINT32(
	 "number",
	 number,
	 1 );

	/* Test error cases
	 */
	result = libevt_record_values_get_number(
	          NULL,
	          &number,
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

	result = libevt_record_values_get_number(
	          record_values,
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

	/* Clean up
	 */
	result = libevt_record_values_free(
	          &record_values,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "record_values",
	 record_values );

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
	if( record_values != NULL )
	{
		libevt_record_values_free(
		 &record_values,
		 NULL );
	}
	return( 0 );
}


/* Tests the libevt_record_values_get_creation_time function
 * Returns 1 if successful or 0 if not
 */
int evt_test_record_values_get_creation_time(
     void )
{
	libcerror_error_t *error              = NULL;
	libevt_record_values_t *record_values = NULL;
	uint32_t posix_time                   = 1289437817;
	int result                            = 0;

	/* Initialize test
	 */
	result = libevt_record_values_initialize(
	          &record_values,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "record_values",
	 record_values );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Read event record data
	 */
	result = libevt_record_values_read_event(
	          record_values,
	          evt_test_record_values_event_record_data1,
	          sizeof( evt_test_record_values_event_record_data1 ),
	          0,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libevt_record_values_get_creation_time(
	          record_values,
	          &posix_time,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EVT_TEST_ASSERT_EQUAL_UINT32(
	 "posix_time",
	 posix_time,
	 1289437817 );

	/* Test error cases
	 */
	result = libevt_record_values_get_creation_time(
	          NULL,
	          &posix_time,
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

	result = libevt_record_values_get_creation_time(
	          record_values,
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

	/* Clean up
	 */
	result = libevt_record_values_free(
	          &record_values,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "record_values",
	 record_values );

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
	if( record_values != NULL )
	{
		libevt_record_values_free(
		 &record_values,
		 NULL );
	}
	return( 0 );
}


/* Tests the libevt_record_values_get_written_time function
 * Returns 1 if successful or 0 if not
 */
int evt_test_record_values_get_written_time(
     void )
{
	libcerror_error_t *error              = NULL;
	libevt_record_values_t *record_values = NULL;
	uint32_t posix_time                   = 1289437817;
	int result                            = 0;

	/* Initialize test
	 */
	result = libevt_record_values_initialize(
	          &record_values,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "record_values",
	 record_values );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Read event record data
	 */
	result = libevt_record_values_read_event(
	          record_values,
	          evt_test_record_values_event_record_data1,
	          sizeof( evt_test_record_values_event_record_data1 ),
	          0,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libevt_record_values_get_written_time(
	          record_values,
	          &posix_time,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EVT_TEST_ASSERT_EQUAL_UINT32(
	 "posix_time",
	 posix_time,
	 1289437817 );

	/* Test error cases
	 */
	result = libevt_record_values_get_written_time(
	          NULL,
	          &posix_time,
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

	result = libevt_record_values_get_written_time(
	          record_values,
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

	/* Clean up
	 */
	result = libevt_record_values_free(
	          &record_values,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "record_values",
	 record_values );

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
	if( record_values != NULL )
	{
		libevt_record_values_free(
		 &record_values,
		 NULL );
	}
	return( 0 );
}


/* Tests the libevt_record_values_get_event_identifier function
 * Returns 1 if successful or 0 if not
 */
int evt_test_record_values_get_event_identifier(
     void )
{
	libcerror_error_t *error              = NULL;
	libevt_record_values_t *record_values = NULL;
	uint32_t event_identifier             = 1073742824;
	int result                            = 0;

	/* Initialize test
	 */
	result = libevt_record_values_initialize(
	          &record_values,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "record_values",
	 record_values );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Read event record data
	 */
	result = libevt_record_values_read_event(
	          record_values,
	          evt_test_record_values_event_record_data1,
	          sizeof( evt_test_record_values_event_record_data1 ),
	          0,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libevt_record_values_get_event_identifier(
	          record_values,
	          &event_identifier,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EVT_TEST_ASSERT_EQUAL_UINT32(
	 "event_identifier",
	 event_identifier,
	 1073742824 );

	/* Test error cases
	 */
	result = libevt_record_values_get_event_identifier(
	          NULL,
	          &event_identifier,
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

	result = libevt_record_values_get_event_identifier(
	          record_values,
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

	/* Clean up
	 */
	result = libevt_record_values_free(
	          &record_values,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "record_values",
	 record_values );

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
	if( record_values != NULL )
	{
		libevt_record_values_free(
		 &record_values,
		 NULL );
	}
	return( 0 );
}


/* Tests the libevt_record_values_get_event_type function
 * Returns 1 if successful or 0 if not
 */
int evt_test_record_values_get_event_type(
     void )
{
	libcerror_error_t *error              = NULL;
	libevt_record_values_t *record_values = NULL;
	uint16_t event_type                   = 4;
	int result                            = 0;

	/* Initialize test
	 */
	result = libevt_record_values_initialize(
	          &record_values,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "record_values",
	 record_values );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Read event record data
	 */
	result = libevt_record_values_read_event(
	          record_values,
	          evt_test_record_values_event_record_data1,
	          sizeof( evt_test_record_values_event_record_data1 ),
	          0,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libevt_record_values_get_event_type(
	          record_values,
	          &event_type,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EVT_TEST_ASSERT_EQUAL_UINT16(
	 "event_type",
	 event_type,
	 4 );

	/* Test error cases
	 */
	result = libevt_record_values_get_event_type(
	          NULL,
	          &event_type,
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

	result = libevt_record_values_get_event_type(
	          record_values,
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

	/* Clean up
	 */
	result = libevt_record_values_free(
	          &record_values,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "record_values",
	 record_values );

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
	if( record_values != NULL )
	{
		libevt_record_values_free(
		 &record_values,
		 NULL );
	}
	return( 0 );
}


/* Tests the libevt_record_values_get_event_category function
 * Returns 1 if successful or 0 if not
 */
int evt_test_record_values_get_event_category(
     void )
{
	libcerror_error_t *error              = NULL;
	libevt_record_values_t *record_values = NULL;
	uint16_t event_category               = 0;
	int result                            = 0;

	/* Initialize test
	 */
	result = libevt_record_values_initialize(
	          &record_values,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "record_values",
	 record_values );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Read event record data
	 */
	result = libevt_record_values_read_event(
	          record_values,
	          evt_test_record_values_event_record_data1,
	          sizeof( evt_test_record_values_event_record_data1 ),
	          0,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libevt_record_values_get_event_category(
	          record_values,
	          &event_category,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EVT_TEST_ASSERT_EQUAL_UINT16(
	 "event_category",
	 event_category,
	 0 );

	/* Test error cases
	 */
	result = libevt_record_values_get_event_category(
	          NULL,
	          &event_category,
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

	result = libevt_record_values_get_event_category(
	          record_values,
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

	/* Clean up
	 */
	result = libevt_record_values_free(
	          &record_values,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "record_values",
	 record_values );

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
	if( record_values != NULL )
	{
		libevt_record_values_free(
		 &record_values,
		 NULL );
	}
	return( 0 );
}


/* Tests the libevt_record_values_get_utf8_source_name_size function
 * Returns 1 if successful or 0 if not
 */
int evt_test_record_values_get_utf8_source_name_size(
     void )
{
	libcerror_error_t *error              = NULL;
	libevt_record_values_t *record_values = NULL;
	size_t utf8_string_size               = 0;
	int result                            = 0;

	/* Initialize test
	 */
	result = libevt_record_values_initialize(
	          &record_values,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "record_values",
	 record_values );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Read event record data
	 */
	result = libevt_record_values_read_event(
	          record_values,
	          evt_test_record_values_event_record_data1,
	          sizeof( evt_test_record_values_event_record_data1 ),
	          0,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libevt_record_values_get_utf8_source_name_size(
	          record_values,
	          &utf8_string_size,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EVT_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size",
	 utf8_string_size,
	 (size_t) 9 );

	/* Test error cases
	 */
	result = libevt_record_values_get_utf8_source_name_size(
	          NULL,
	          &utf8_string_size,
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

	result = libevt_record_values_get_utf8_source_name_size(
	          record_values,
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

	/* Clean up
	 */
	result = libevt_record_values_free(
	          &record_values,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "record_values",
	 record_values );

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
	if( record_values != NULL )
	{
		libevt_record_values_free(
		 &record_values,
		 NULL );
	}
	return( 0 );
}


/* Tests the libevt_record_values_get_utf16_source_name_size function
 * Returns 1 if successful or 0 if not
 */
int evt_test_record_values_get_utf16_source_name_size(
     void )
{
	libcerror_error_t *error              = NULL;
	libevt_record_values_t *record_values = NULL;
	size_t utf16_string_size              = 0;
	int result                            = 0;

	/* Initialize test
	 */
	result = libevt_record_values_initialize(
	          &record_values,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "record_values",
	 record_values );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Read event record data
	 */
	result = libevt_record_values_read_event(
	          record_values,
	          evt_test_record_values_event_record_data1,
	          sizeof( evt_test_record_values_event_record_data1 ),
	          0,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libevt_record_values_get_utf16_source_name_size(
	          record_values,
	          &utf16_string_size,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EVT_TEST_ASSERT_EQUAL_SIZE(
	 "utf16_string_size",
	 utf16_string_size,
	 (size_t) 9 );

	/* Test error cases
	 */
	result = libevt_record_values_get_utf16_source_name_size(
	          NULL,
	          &utf16_string_size,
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

	result = libevt_record_values_get_utf16_source_name_size(
	          record_values,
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

	/* Clean up
	 */
	result = libevt_record_values_free(
	          &record_values,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "record_values",
	 record_values );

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
	if( record_values != NULL )
	{
		libevt_record_values_free(
		 &record_values,
		 NULL );
	}
	return( 0 );
}


/* Tests the libevt_record_values_get_utf8_computer_name_size function
 * Returns 1 if successful or 0 if not
 */
int evt_test_record_values_get_utf8_computer_name_size(
     void )
{
	libcerror_error_t *error              = NULL;
	libevt_record_values_t *record_values = NULL;
	size_t utf8_string_size               = 0;
	int result                            = 0;

	/* Initialize test
	 */
	result = libevt_record_values_initialize(
	          &record_values,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "record_values",
	 record_values );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Read event record data
	 */
	result = libevt_record_values_read_event(
	          record_values,
	          evt_test_record_values_event_record_data1,
	          sizeof( evt_test_record_values_event_record_data1 ),
	          0,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libevt_record_values_get_utf8_computer_name_size(
	          record_values,
	          &utf8_string_size,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EVT_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size",
	 utf8_string_size,
	 (size_t) 15 );

	/* Test error cases
	 */
	result = libevt_record_values_get_utf8_computer_name_size(
	          NULL,
	          &utf8_string_size,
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

	result = libevt_record_values_get_utf8_computer_name_size(
	          record_values,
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

	/* Clean up
	 */
	result = libevt_record_values_free(
	          &record_values,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "record_values",
	 record_values );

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
	if( record_values != NULL )
	{
		libevt_record_values_free(
		 &record_values,
		 NULL );
	}
	return( 0 );
}


/* Tests the libevt_record_values_get_utf16_computer_name_size function
 * Returns 1 if successful or 0 if not
 */
int evt_test_record_values_get_utf16_computer_name_size(
     void )
{
	libcerror_error_t *error              = NULL;
	libevt_record_values_t *record_values = NULL;
	size_t utf16_string_size              = 0;
	int result                            = 0;

	/* Initialize test
	 */
	result = libevt_record_values_initialize(
	          &record_values,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "record_values",
	 record_values );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Read event record data
	 */
	result = libevt_record_values_read_event(
	          record_values,
	          evt_test_record_values_event_record_data1,
	          sizeof( evt_test_record_values_event_record_data1 ),
	          0,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libevt_record_values_get_utf16_computer_name_size(
	          record_values,
	          &utf16_string_size,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EVT_TEST_ASSERT_EQUAL_SIZE(
	 "utf16_string_size",
	 utf16_string_size,
	 (size_t) 15 );

	/* Test error cases
	 */
	result = libevt_record_values_get_utf16_computer_name_size(
	          NULL,
	          &utf16_string_size,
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

	result = libevt_record_values_get_utf16_computer_name_size(
	          record_values,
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

	/* Clean up
	 */
	result = libevt_record_values_free(
	          &record_values,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "record_values",
	 record_values );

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
	if( record_values != NULL )
	{
		libevt_record_values_free(
		 &record_values,
		 NULL );
	}
	return( 0 );
}


/* Tests the libevt_record_values_get_utf8_user_security_identifier_size function
 * Returns 1 if successful or 0 if not
 */
int evt_test_record_values_get_utf8_user_security_identifier_size(
     void )
{
	libcerror_error_t *error              = NULL;
	libevt_record_values_t *record_values = NULL;
	size_t utf8_string_size               = 0;
	int result                            = 0;

	/* Initialize test
	 */
	result = libevt_record_values_initialize(
	          &record_values,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "record_values",
	 record_values );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Read event record data
	 */
	result = libevt_record_values_read_event(
	          record_values,
	          evt_test_record_values_event_record_data1,
	          sizeof( evt_test_record_values_event_record_data1 ),
	          0,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libevt_record_values_get_utf8_user_security_identifier_size(
	          record_values,
	          &utf8_string_size,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevt_record_values_get_utf8_user_security_identifier_size(
	          NULL,
	          &utf8_string_size,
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

	result = libevt_record_values_get_utf8_user_security_identifier_size(
	          record_values,
	          NULL,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = libevt_record_values_free(
	          &record_values,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "record_values",
	 record_values );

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
	if( record_values != NULL )
	{
		libevt_record_values_free(
		 &record_values,
		 NULL );
	}
	return( 0 );
}


/* Tests the libevt_record_values_get_utf16_user_security_identifier_size function
 * Returns 1 if successful or 0 if not
 */
int evt_test_record_values_get_utf16_user_security_identifier_size(
     void )
{
	libcerror_error_t *error              = NULL;
	libevt_record_values_t *record_values = NULL;
	size_t utf16_string_size              = 0;
	int result                            = 0;

	/* Initialize test
	 */
	result = libevt_record_values_initialize(
	          &record_values,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "record_values",
	 record_values );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Read event record data
	 */
	result = libevt_record_values_read_event(
	          record_values,
	          evt_test_record_values_event_record_data1,
	          sizeof( evt_test_record_values_event_record_data1 ),
	          0,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libevt_record_values_get_utf16_user_security_identifier_size(
	          record_values,
	          &utf16_string_size,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevt_record_values_get_utf16_user_security_identifier_size(
	          NULL,
	          &utf16_string_size,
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

	result = libevt_record_values_get_utf16_user_security_identifier_size(
	          record_values,
	          NULL,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = libevt_record_values_free(
	          &record_values,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "record_values",
	 record_values );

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
	if( record_values != NULL )
	{
		libevt_record_values_free(
		 &record_values,
		 NULL );
	}
	return( 0 );
}


/* Tests the libevt_record_values_get_utf8_source_name function
 * Returns 1 if successful or 0 if not
 */
int evt_test_record_values_get_utf8_source_name(
     void )
{
	uint8_t utf8_string[ 32 ];

	uint8_t expected_utf8_string[ 9 ] = {
		'L', 'o', 'a', 'd', 'P', 'e', 'r', 'f', 0 };

	libcerror_error_t *error              = NULL;
	libevt_record_values_t *record_values = NULL;
	int result                            = 0;

	/* Initialize test
	 */
	result = libevt_record_values_initialize(
	          &record_values,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "record_values",
	 record_values );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Read event record data
	 */
	result = libevt_record_values_read_event(
	          record_values,
	          evt_test_record_values_event_record_data1,
	          sizeof( evt_test_record_values_event_record_data1 ),
	          0,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libevt_record_values_get_utf8_source_name(
	          record_values,
	          utf8_string,
	          32,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          utf8_string,
	          expected_utf8_string,
	          9 );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libevt_record_values_get_utf8_source_name(
	          NULL,
	          utf8_string,
	          32,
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

	result = libevt_record_values_get_utf8_source_name(
	          record_values,
	          NULL,
	          32,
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

	result = libevt_record_values_get_utf8_source_name(
	          record_values,
	          utf8_string,
	          (size_t) SSIZE_MAX + 1,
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

	/* Clean up
	 */
	result = libevt_record_values_free(
	          &record_values,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "record_values",
	 record_values );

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
	if( record_values != NULL )
	{
		libevt_record_values_free(
		 &record_values,
		 NULL );
	}
	return( 0 );
}


/* Tests the libevt_record_values_get_utf16_source_name function
 * Returns 1 if successful or 0 if not
 */
int evt_test_record_values_get_utf16_source_name(
     void )
{
	uint16_t utf16_string[ 32 ];

	uint16_t expected_utf16_string[ 9 ] = {
		'L', 'o', 'a', 'd', 'P', 'e', 'r', 'f', 0 };

	libcerror_error_t *error              = NULL;
	libevt_record_values_t *record_values = NULL;
	int result                            = 0;

	/* Initialize test
	 */
	result = libevt_record_values_initialize(
	          &record_values,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "record_values",
	 record_values );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Read event record data
	 */
	result = libevt_record_values_read_event(
	          record_values,
	          evt_test_record_values_event_record_data1,
	          sizeof( evt_test_record_values_event_record_data1 ),
	          0,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libevt_record_values_get_utf16_source_name(
	          record_values,
	          utf16_string,
	          32,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          utf16_string,
	          expected_utf16_string,
	          18 );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libevt_record_values_get_utf16_source_name(
	          NULL,
	          utf16_string,
	          32,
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

	result = libevt_record_values_get_utf16_source_name(
	          record_values,
	          NULL,
	          32,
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

	result = libevt_record_values_get_utf16_source_name(
	          record_values,
	          utf16_string,
	          (size_t) SSIZE_MAX + 1,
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

	/* Clean up
	 */
	result = libevt_record_values_free(
	          &record_values,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "record_values",
	 record_values );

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
	if( record_values != NULL )
	{
		libevt_record_values_free(
		 &record_values,
		 NULL );
	}
	return( 0 );
}


/* Tests the libevt_record_values_get_utf8_computer_name function
 * Returns 1 if successful or 0 if not
 */
int evt_test_record_values_get_utf8_computer_name(
     void )
{
	uint8_t utf8_string[ 32 ];

	uint8_t expected_utf8_string[ 15 ] = {
		'W', 'K', 'S', '-', 'W', 'I', 'N', 'X', 'P', '3', '2', 'B', 'I', 'T', 0 };

	libcerror_error_t *error              = NULL;
	libevt_record_values_t *record_values = NULL;
	int result                            = 0;

	/* Initialize test
	 */
	result = libevt_record_values_initialize(
	          &record_values,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "record_values",
	 record_values );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Read event record data
	 */
	result = libevt_record_values_read_event(
	          record_values,
	          evt_test_record_values_event_record_data1,
	          sizeof( evt_test_record_values_event_record_data1 ),
	          0,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libevt_record_values_get_utf8_computer_name(
	          record_values,
	          utf8_string,
	          32,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          utf8_string,
	          expected_utf8_string,
	          15 );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libevt_record_values_get_utf8_computer_name(
	          NULL,
	          utf8_string,
	          32,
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

	result = libevt_record_values_get_utf8_computer_name(
	          record_values,
	          NULL,
	          32,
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

	result = libevt_record_values_get_utf8_computer_name(
	          record_values,
	          utf8_string,
	          (size_t) SSIZE_MAX + 1,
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

	/* Clean up
	 */
	result = libevt_record_values_free(
	          &record_values,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "record_values",
	 record_values );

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
	if( record_values != NULL )
	{
		libevt_record_values_free(
		 &record_values,
		 NULL );
	}
	return( 0 );
}


/* Tests the libevt_record_values_get_utf16_computer_name function
 * Returns 1 if successful or 0 if not
 */
int evt_test_record_values_get_utf16_computer_name(
     void )
{
	uint16_t utf16_string[ 32 ];

	uint16_t expected_utf16_string[ 15 ] = {
		'W', 'K', 'S', '-', 'W', 'I', 'N', 'X', 'P', '3', '2', 'B', 'I', 'T', 0 };

	libcerror_error_t *error              = NULL;
	libevt_record_values_t *record_values = NULL;
	int result                            = 0;

	/* Initialize test
	 */
	result = libevt_record_values_initialize(
	          &record_values,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "record_values",
	 record_values );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Read event record data
	 */
	result = libevt_record_values_read_event(
	          record_values,
	          evt_test_record_values_event_record_data1,
	          sizeof( evt_test_record_values_event_record_data1 ),
	          0,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libevt_record_values_get_utf16_computer_name(
	          record_values,
	          utf16_string,
	          32,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          utf16_string,
	          expected_utf16_string,
	          30 );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libevt_record_values_get_utf16_computer_name(
	          NULL,
	          utf16_string,
	          32,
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

	result = libevt_record_values_get_utf16_computer_name(
	          record_values,
	          NULL,
	          32,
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

	result = libevt_record_values_get_utf16_computer_name(
	          record_values,
	          utf16_string,
	          (size_t) SSIZE_MAX + 1,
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

	/* Clean up
	 */
	result = libevt_record_values_free(
	          &record_values,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "record_values",
	 record_values );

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
	if( record_values != NULL )
	{
		libevt_record_values_free(
		 &record_values,
		 NULL );
	}
	return( 0 );
}


/* Tests the libevt_record_values_get_utf8_user_security_identifier function
 * Returns 1 if successful or 0 if not
 */
int evt_test_record_values_get_utf8_user_security_identifier(
     void )
{
	uint8_t utf8_string[ 32 ];

	libcerror_error_t *error              = NULL;
	libevt_record_values_t *record_values = NULL;
	int result                            = 0;

	/* Initialize test
	 */
	result = libevt_record_values_initialize(
	          &record_values,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "record_values",
	 record_values );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Read event record data
	 */
	result = libevt_record_values_read_event(
	          record_values,
	          evt_test_record_values_event_record_data1,
	          sizeof( evt_test_record_values_event_record_data1 ),
	          0,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libevt_record_values_get_utf8_user_security_identifier(
	          record_values,
	          utf8_string,
	          32,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevt_record_values_get_utf8_user_security_identifier(
	          NULL,
	          utf8_string,
	          32,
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

	result = libevt_record_values_get_utf8_user_security_identifier(
	          record_values,
	          NULL,
	          32,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevt_record_values_get_utf8_user_security_identifier(
	          record_values,
	          utf8_string,
	          (size_t) SSIZE_MAX + 1,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = libevt_record_values_free(
	          &record_values,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "record_values",
	 record_values );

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
	if( record_values != NULL )
	{
		libevt_record_values_free(
		 &record_values,
		 NULL );
	}
	return( 0 );
}


/* Tests the libevt_record_values_get_utf16_user_security_identifier function
 * Returns 1 if successful or 0 if not
 */
int evt_test_record_values_get_utf16_user_security_identifier(
     void )
{
	uint16_t utf16_string[ 32 ];

	libcerror_error_t *error              = NULL;
	libevt_record_values_t *record_values = NULL;
	int result                            = 0;

	/* Initialize test
	 */
	result = libevt_record_values_initialize(
	          &record_values,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "record_values",
	 record_values );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Read event record data
	 */
	result = libevt_record_values_read_event(
	          record_values,
	          evt_test_record_values_event_record_data1,
	          sizeof( evt_test_record_values_event_record_data1 ),
	          0,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libevt_record_values_get_utf16_user_security_identifier(
	          record_values,
	          utf16_string,
	          32,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevt_record_values_get_utf16_user_security_identifier(
	          NULL,
	          utf16_string,
	          32,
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

	result = libevt_record_values_get_utf16_user_security_identifier(
	          record_values,
	          NULL,
	          32,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevt_record_values_get_utf16_user_security_identifier(
	          record_values,
	          utf16_string,
	          (size_t) SSIZE_MAX + 1,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = libevt_record_values_free(
	          &record_values,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "record_values",
	 record_values );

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
	if( record_values != NULL )
	{
		libevt_record_values_free(
		 &record_values,
		 NULL );
	}
	return( 0 );
}


/* Tests the libevt_record_values_get_number_of_strings function
 * Returns 1 if successful or 0 if not
 */
int evt_test_record_values_get_number_of_strings(
     void )
{
	libcerror_error_t *error              = NULL;
	libevt_record_values_t *record_values = NULL;
	int number_of_strings                 = 0;
	int result                            = 0;

	/* Initialize test
	 */
	result = libevt_record_values_initialize(
	          &record_values,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "record_values",
	 record_values );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Read event record data
	 */
	result = libevt_record_values_read_event(
	          record_values,
	          evt_test_record_values_event_record_data1,
	          sizeof( evt_test_record_values_event_record_data1 ),
	          0,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libevt_record_values_get_number_of_strings(
	          record_values,
	          &number_of_strings,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "number_of_strings",
	 number_of_strings,
	 2 );

	/* Test error cases
	 */
	result = libevt_record_values_get_number_of_strings(
	          NULL,
	          &number_of_strings,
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

	result = libevt_record_values_get_number_of_strings(
	          record_values,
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

	/* Clean up
	 */
	result = libevt_record_values_free(
	          &record_values,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "record_values",
	 record_values );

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
	if( record_values != NULL )
	{
		libevt_record_values_free(
		 &record_values,
		 NULL );
	}
	return( 0 );
}


/* Tests the libevt_record_values_get_utf8_string_size function
 * Returns 1 if successful or 0 if not
 */
int evt_test_record_values_get_utf8_string_size(
     void )
{
	libcerror_error_t *error              = NULL;
	libevt_record_values_t *record_values = NULL;
	size_t utf8_string_size               = 0;
	int result                            = 0;

	/* Initialize test
	 */
	result = libevt_record_values_initialize(
	          &record_values,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "record_values",
	 record_values );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Read event record data
	 */
	result = libevt_record_values_read_event(
	          record_values,
	          evt_test_record_values_event_record_data1,
	          sizeof( evt_test_record_values_event_record_data1 ),
	          0,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libevt_record_values_get_utf8_string_size(
	          record_values,
	          0,
	          &utf8_string_size,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EVT_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size",
	 utf8_string_size,
	 (size_t) 5 );

	result = libevt_record_values_get_utf8_string_size(
	          record_values,
	          1,
	          &utf8_string_size,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EVT_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size",
	 utf8_string_size,
	 (size_t) 9 );

	/* Test error cases
	 */
	result = libevt_record_values_get_utf8_string_size(
	          NULL,
	          0,
	          &utf8_string_size,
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

	result = libevt_record_values_get_utf8_string_size(
	          record_values,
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

	result = libevt_record_values_get_utf8_string_size(
	          record_values,
	          2,
	          &utf8_string_size,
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

	/* Clean up
	 */
	result = libevt_record_values_free(
	          &record_values,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "record_values",
	 record_values );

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
	if( record_values != NULL )
	{
		libevt_record_values_free(
		 &record_values,
		 NULL );
	}
	return( 0 );
}


/* Tests the libevt_record_values_get_utf16_string_size function
 * Returns 1 if successful or 0 if not
 */
int evt_test_record_values_get_utf16_string_size(
     void )
{
	libcerror_error_t *error              = NULL;
	libevt_record_values_t *record_values = NULL;
	size_t utf16_string_size              = 0;
	int result                            = 0;

	/* Initialize test
	 */
	result = libevt_record_values_initialize(
	          &record_values,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "record_values",
	 record_values );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Read event record data
	 */
	result = libevt_record_values_read_event(
	          record_values,
	          evt_test_record_values_event_record_data1,
	          sizeof( evt_test_record_values_event_record_data1 ),
	          0,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libevt_record_values_get_utf16_string_size(
	          record_values,
	          0,
	          &utf16_string_size,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EVT_TEST_ASSERT_EQUAL_SIZE(
	 "utf16_string_size",
	 utf16_string_size,
	 (size_t) 5 );

	result = libevt_record_values_get_utf16_string_size(
	          record_values,
	          1,
	          &utf16_string_size,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EVT_TEST_ASSERT_EQUAL_SIZE(
	 "utf16_string_size",
	 utf16_string_size,
	 (size_t) 9 );

	/* Test error cases
	 */
	result = libevt_record_values_get_utf16_string_size(
	          NULL,
	          0,
	          &utf16_string_size,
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

	result = libevt_record_values_get_utf16_string_size(
	          record_values,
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

	result = libevt_record_values_get_utf16_string_size(
	          record_values,
	          2,
	          &utf16_string_size,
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

	/* Clean up
	 */
	result = libevt_record_values_free(
	          &record_values,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "record_values",
	 record_values );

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
	if( record_values != NULL )
	{
		libevt_record_values_free(
		 &record_values,
		 NULL );
	}
	return( 0 );
}


/* Tests the libevt_record_values_get_utf8_string function
 * Returns 1 if successful or 0 if not
 */
int evt_test_record_values_get_utf8_string(
     void )
{
	uint8_t utf8_string[ 32 ];

	uint8_t expected_utf8_string0[ 5 ] = {
		'R', 'S', 'V', 'P', 0 };

	uint8_t expected_utf8_string1[ 9 ] = {
		'Q', 'o', 'S', ' ', 'R', 'S', 'V', 'P', 0 };

	libcerror_error_t *error              = NULL;
	libevt_record_values_t *record_values = NULL;
	int result                            = 0;

	/* Initialize test
	 */
	result = libevt_record_values_initialize(
	          &record_values,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "record_values",
	 record_values );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Read event record data
	 */
	result = libevt_record_values_read_event(
	          record_values,
	          evt_test_record_values_event_record_data1,
	          sizeof( evt_test_record_values_event_record_data1 ),
	          0,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libevt_record_values_get_utf8_string(
	          record_values,
	          0,
	          utf8_string,
	          32,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          utf8_string,
	          expected_utf8_string0,
	          5 );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libevt_record_values_get_utf8_string(
	          record_values,
	          1,
	          utf8_string,
	          32,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          utf8_string,
	          expected_utf8_string1,
	          9 );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libevt_record_values_get_utf8_string(
	          NULL,
	          0,
	          utf8_string,
	          32,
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

	result = libevt_record_values_get_utf8_string(
	          record_values,
	          0,
	          NULL,
	          32,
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

	result = libevt_record_values_get_utf8_string(
	          record_values,
	          2,
	          utf8_string,
	          32,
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

	/* Clean up
	 */
	result = libevt_record_values_free(
	          &record_values,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "record_values",
	 record_values );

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
	if( record_values != NULL )
	{
		libevt_record_values_free(
		 &record_values,
		 NULL );
	}
	return( 0 );
}


/* Tests the libevt_record_values_get_utf16_string function
 * Returns 1 if successful or 0 if not
 */
int evt_test_record_values_get_utf16_string(
     void )
{
	uint16_t utf16_string[ 32 ];

	uint16_t expected_utf16_string0[ 5 ] = {
		'R', 'S', 'V', 'P', 0 };

	uint16_t expected_utf16_string1[ 9 ] = {
		'Q', 'o', 'S', ' ', 'R', 'S', 'V', 'P', 0 };

	libcerror_error_t *error              = NULL;
	libevt_record_values_t *record_values = NULL;
	int result                            = 0;

	/* Initialize test
	 */
	result = libevt_record_values_initialize(
	          &record_values,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "record_values",
	 record_values );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Read event record data
	 */
	result = libevt_record_values_read_event(
	          record_values,
	          evt_test_record_values_event_record_data1,
	          sizeof( evt_test_record_values_event_record_data1 ),
	          0,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libevt_record_values_get_utf16_string(
	          record_values,
	          0,
	          utf16_string,
	          32,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          utf16_string,
	          expected_utf16_string0,
	          10 );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libevt_record_values_get_utf16_string(
	          record_values,
	          1,
	          utf16_string,
	          32,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          utf16_string,
	          expected_utf16_string1,
	          18 );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libevt_record_values_get_utf16_string(
	          NULL,
	          0,
	          utf16_string,
	          32,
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

	result = libevt_record_values_get_utf16_string(
	          record_values,
	          0,
	          NULL,
	          32,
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

	result = libevt_record_values_get_utf16_string(
	          record_values,
	          2,
	          utf16_string,
	          32,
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

	/* Clean up
	 */
	result = libevt_record_values_free(
	          &record_values,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "record_values",
	 record_values );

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
	if( record_values != NULL )
	{
		libevt_record_values_free(
		 &record_values,
		 NULL );
	}
	return( 0 );
}


/* Tests the libevt_record_values_get_data_size function
 * Returns 1 if successful or 0 if not
 */
int evt_test_record_values_get_data_size(
     void )
{
	libcerror_error_t *error              = NULL;
	libevt_record_values_t *record_values = NULL;
	size_t data_size                      = 0;
	int result                            = 0;

	/* Initialize test
	 */
	result = libevt_record_values_initialize(
	          &record_values,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "record_values",
	 record_values );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Read event record data
	 */
	result = libevt_record_values_read_event(
	          record_values,
	          evt_test_record_values_event_record_data1,
	          sizeof( evt_test_record_values_event_record_data1 ),
	          0,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libevt_record_values_get_data_size(
	          record_values,
	          &data_size,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EVT_TEST_ASSERT_EQUAL_SIZE(
	 "data_size",
	 data_size,
	 (size_t) 4 );

	/* Test error cases
	 */
	result = libevt_record_values_get_data_size(
	          NULL,
	          &data_size,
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

	result = libevt_record_values_get_data_size(
	          record_values,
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

	/* Clean up
	 */
	result = libevt_record_values_free(
	          &record_values,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "record_values",
	 record_values );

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
	if( record_values != NULL )
	{
		libevt_record_values_free(
		 &record_values,
		 NULL );
	}
	return( 0 );
}


/* Tests the libevt_record_values_get_data function
 * Returns 1 if successful or 0 if not
 */
int evt_test_record_values_get_data(
     void )
{
	uint8_t data[ 32 ];

	uint8_t expected_data[ 4 ] = {
		0x0c, 0x14, 0x00, 0x00 };

	libcerror_error_t *error              = NULL;
	libevt_record_values_t *record_values = NULL;
	int result                            = 0;

	/* Initialize test
	 */
	result = libevt_record_values_initialize(
	          &record_values,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "record_values",
	 record_values );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Read event record data
	 */
	result = libevt_record_values_read_event(
	          record_values,
	          evt_test_record_values_event_record_data1,
	          sizeof( evt_test_record_values_event_record_data1 ),
	          0,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libevt_record_values_get_data(
	          record_values,
	          data,
	          32,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          data,
	          expected_data,
	          4 );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libevt_record_values_get_data(
	          NULL,
	          data,
	          32,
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

	result = libevt_record_values_get_data(
	          record_values,
	          NULL,
	          32,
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

	result = libevt_record_values_get_data(
	          record_values,
	          data,
	          (size_t) SSIZE_MAX + 1,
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

	/* Clean up
	 */
	result = libevt_record_values_free(
	          &record_values,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "record_values",
	 record_values );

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
	if( record_values != NULL )
	{
		libevt_record_values_free(
		 &record_values,
		 NULL );
	}
	return( 0 );
}

/* Tests extra record_values cases (SID present, read_event failures, read_file_io_handle args)
 * Returns 1 if successful or 0 if not
 */
int evt_test_record_values_extra_cases(
     void )
{
	uint8_t record_data[ 156 ] = {
		0x9c, 0x00, 0x00, 0x00, 0x4c, 0x66, 0x4c, 0x65, 0x01, 0x00, 0x00, 0x00, 0x79, 0x42, 0xdb, 0x4c,
		0x79, 0x42, 0xdb, 0x4c, 0xe8, 0x03, 0x00, 0x40, 0x04, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x74, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x00, 0x00, 0x68, 0x00, 0x00, 0x00,
		0x04, 0x00, 0x00, 0x00, 0x90, 0x00, 0x00, 0x00, 0x4c, 0x00, 0x6f, 0x00, 0x61, 0x00, 0x64, 0x00,
		0x50, 0x00, 0x65, 0x00, 0x72, 0x00, 0x66, 0x00, 0x00, 0x00, 0x57, 0x00, 0x4b, 0x00, 0x53, 0x00,
		0x2d, 0x00, 0x57, 0x00, 0x49, 0x00, 0x4e, 0x00, 0x58, 0x00, 0x50, 0x00, 0x33, 0x00, 0x32, 0x00,
		0x42, 0x00, 0x49, 0x00, 0x54, 0x00, 0x00, 0x00, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x05,
		0x20, 0x00, 0x00, 0x00, 0x52, 0x00, 0x53, 0x00, 0x56, 0x00, 0x50, 0x00, 0x00, 0x00, 0x51, 0x00,
		0x6f, 0x00, 0x53, 0x00, 0x20, 0x00, 0x52, 0x00, 0x53, 0x00, 0x56, 0x00, 0x50, 0x00, 0x00, 0x00,
		0x0c, 0x14, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x9c, 0x00, 0x00, 0x00 };

	uint8_t corrupt_record_data[ 160 ];
	uint8_t utf8_string[ 32 ];
	uint16_t utf16_string[ 32 ];

	libcerror_error_t *error              = NULL;
	libevt_io_handle_t *io_handle         = NULL;
	libevt_record_values_t *record_values = NULL;
	off64_t file_offset                   = 0;
	size_t string_size                    = 0;
	uint8_t has_wrapped                   = 0;
	int result                            = 0;

	result = libevt_io_handle_initialize(
	          &io_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libevt_record_values_initialize(
	          &record_values,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test NULL file_offset and NULL has_wrapped in read_file_io_handle
	 */
	result = libevt_record_values_read_file_io_handle(
	          record_values,
	          (libbfio_handle_t *) 0x12345678UL,
	          io_handle,
	          NULL,
	          &has_wrapped,
	          0,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libevt_record_values_read_file_io_handle(
	          record_values,
	          (libbfio_handle_t *) 0x12345678UL,
	          io_handle,
	          &file_offset,
	          NULL,
	          0,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test read_event with valid SID record
	 */
	result = libevt_record_values_read_event(
	          record_values,
	          record_data,
	          156,
	          1,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test user SID getters when SID is present (including error paths)
	 */
	result = libevt_record_values_get_utf8_user_security_identifier_size(
	          record_values,
	          &string_size,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libevt_record_values_get_utf8_user_security_identifier_size(
	          record_values,
	          NULL,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libevt_record_values_get_utf8_user_security_identifier(
	          record_values,
	          utf8_string,
	          32,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libevt_record_values_get_utf8_user_security_identifier(
	          record_values,
	          utf8_string,
	          2,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libevt_record_values_get_utf16_user_security_identifier_size(
	          record_values,
	          &string_size,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libevt_record_values_get_utf16_user_security_identifier_size(
	          record_values,
	          NULL,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libevt_record_values_get_utf16_user_security_identifier(
	          record_values,
	          utf16_string,
	          32,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libevt_record_values_get_utf16_user_security_identifier(
	          record_values,
	          utf16_string,
	          2,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libevt_record_values_free(
	          &record_values,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test read_event failure with invalid data and strict_mode mismatches
	 */
	result = libevt_record_values_initialize(
	          &record_values,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libevt_record_values_read_event(
	          record_values,
	          record_data,
	          4,
	          1,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	if( memory_set(
	     corrupt_record_data,
	     0,
	     sizeof( corrupt_record_data ) ) == NULL )
	{
		goto on_error;
	}
	if( memory_copy(
	     corrupt_record_data,
	     record_data,
	     156 ) == NULL )
	{
		goto on_error;
	}
	/* Mismatch between record_data_size (160) and event_record->record_size (156) in strict_mode
	 */
	result = libevt_record_values_read_event(
	          record_values,
	          corrupt_record_data,
	          160,
	          1,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Mismatch between record_size and copy_of_record_size in strict_mode
	 */
	corrupt_record_data[ 152 ] = 0x98;

	result = libevt_record_values_read_event(
	          record_values,
	          corrupt_record_data,
	          156,
	          1,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_EVT_TEST_MEMORY )

	/* Test malloc failure in read_event
	 */
	evt_test_malloc_attempts_before_fail = 0;

	result = libevt_record_values_read_event(
	          record_values,
	          record_data,
	          156,
	          1,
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

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_EVT_TEST_MEMORY ) */

	result = libevt_record_values_free(
	          &record_values,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libevt_io_handle_free(
	          &io_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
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
	if( record_values != NULL )
	{
		libevt_record_values_free(
		 &record_values,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libevt_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBEVT_DLL_IMPORT ) */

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

#if defined( __GNUC__ ) && !defined( LIBEVT_DLL_IMPORT )

	EVT_TEST_RUN(
	 "libevt_record_values_initialize",
	 evt_test_record_values_initialize );

	EVT_TEST_RUN(
	 "libevt_record_values_free",
	 evt_test_record_values_free );

	EVT_TEST_RUN(
	 "libevt_record_values_read_file_io_handle",
	 evt_test_record_values_read_file_io_handle );

	EVT_TEST_RUN(
	 "libevt_record_values_read_event",
	 evt_test_record_values_read_event );

	EVT_TEST_RUN(
	 "libevt_record_values_get_type",
	 evt_test_record_values_get_type );

	EVT_TEST_RUN(
	 "libevt_record_values_get_offset",
	 evt_test_record_values_get_offset );

	EVT_TEST_RUN(
	 "libevt_record_values_get_number",
	 evt_test_record_values_get_number );

	EVT_TEST_RUN(
	 "libevt_record_values_get_creation_time",
	 evt_test_record_values_get_creation_time );

	EVT_TEST_RUN(
	 "libevt_record_values_get_written_time",
	 evt_test_record_values_get_written_time );

	EVT_TEST_RUN(
	 "libevt_record_values_get_event_identifier",
	 evt_test_record_values_get_event_identifier );

	EVT_TEST_RUN(
	 "libevt_record_values_get_event_type",
	 evt_test_record_values_get_event_type );

	EVT_TEST_RUN(
	 "libevt_record_values_get_event_category",
	 evt_test_record_values_get_event_category );

	EVT_TEST_RUN(
	 "libevt_record_values_get_utf8_source_name_size",
	 evt_test_record_values_get_utf8_source_name_size );

	EVT_TEST_RUN(
	 "libevt_record_values_get_utf16_source_name_size",
	 evt_test_record_values_get_utf16_source_name_size );

	EVT_TEST_RUN(
	 "libevt_record_values_get_utf8_computer_name_size",
	 evt_test_record_values_get_utf8_computer_name_size );

	EVT_TEST_RUN(
	 "libevt_record_values_get_utf16_computer_name_size",
	 evt_test_record_values_get_utf16_computer_name_size );

	EVT_TEST_RUN(
	 "libevt_record_values_get_utf8_user_security_identifier_size",
	 evt_test_record_values_get_utf8_user_security_identifier_size );

	EVT_TEST_RUN(
	 "libevt_record_values_get_utf16_user_security_identifier_size",
	 evt_test_record_values_get_utf16_user_security_identifier_size );

	EVT_TEST_RUN(
	 "libevt_record_values_get_utf8_source_name",
	 evt_test_record_values_get_utf8_source_name );

	EVT_TEST_RUN(
	 "libevt_record_values_get_utf16_source_name",
	 evt_test_record_values_get_utf16_source_name );

	EVT_TEST_RUN(
	 "libevt_record_values_get_utf8_computer_name",
	 evt_test_record_values_get_utf8_computer_name );

	EVT_TEST_RUN(
	 "libevt_record_values_get_utf16_computer_name",
	 evt_test_record_values_get_utf16_computer_name );

	EVT_TEST_RUN(
	 "libevt_record_values_get_utf8_user_security_identifier",
	 evt_test_record_values_get_utf8_user_security_identifier );

	EVT_TEST_RUN(
	 "libevt_record_values_get_utf16_user_security_identifier",
	 evt_test_record_values_get_utf16_user_security_identifier );

	EVT_TEST_RUN(
	 "libevt_record_values_get_number_of_strings",
	 evt_test_record_values_get_number_of_strings );

	EVT_TEST_RUN(
	 "libevt_record_values_get_utf8_string_size",
	 evt_test_record_values_get_utf8_string_size );

	EVT_TEST_RUN(
	 "libevt_record_values_get_utf16_string_size",
	 evt_test_record_values_get_utf16_string_size );

	EVT_TEST_RUN(
	 "libevt_record_values_get_utf8_string",
	 evt_test_record_values_get_utf8_string );

	EVT_TEST_RUN(
	 "libevt_record_values_get_utf16_string",
	 evt_test_record_values_get_utf16_string );

	EVT_TEST_RUN(
	 "libevt_record_values_get_data_size",
	 evt_test_record_values_get_data_size );

	EVT_TEST_RUN(
	 "libevt_record_values_get_data",
	 evt_test_record_values_get_data );

	EVT_TEST_RUN(
	 "libevt_record_values_read_element_data",
	 evt_test_record_values_read_element_data );

	EVT_TEST_RUN(
	 "libevt_record_values_extra_cases",
	 evt_test_record_values_extra_cases );

#endif /* defined( __GNUC__ ) && !defined( LIBEVT_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBEVT_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}

