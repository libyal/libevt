/*
 * Library record type test program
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

#include "../libevt/libevt_record.h"
#include "../libevt/libevt_record_values.h"

/* Test data containing an event record
 */
uint8_t evt_test_record_data1[ 144 ] = {
	0x90, 0x00, 0x00, 0x00, 0x4c, 0x66, 0x4c, 0x65, 0x01, 0x00, 0x00, 0x00, 0x79, 0x42, 0xdb, 0x4c,
	0x79, 0x42, 0xdb, 0x4c, 0xe8, 0x03, 0x00, 0x40, 0x04, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x68, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x68, 0x00, 0x00, 0x00,
	0x04, 0x00, 0x00, 0x00, 0x84, 0x00, 0x00, 0x00, 0x4c, 0x00, 0x6f, 0x00, 0x61, 0x00, 0x64, 0x00,
	0x50, 0x00, 0x65, 0x00, 0x72, 0x00, 0x66, 0x00, 0x00, 0x00, 0x57, 0x00, 0x4b, 0x00, 0x53, 0x00,
	0x2d, 0x00, 0x57, 0x00, 0x49, 0x00, 0x4e, 0x00, 0x58, 0x00, 0x50, 0x00, 0x33, 0x00, 0x32, 0x00,
	0x42, 0x00, 0x49, 0x00, 0x54, 0x00, 0x00, 0x00, 0x52, 0x00, 0x53, 0x00, 0x56, 0x00, 0x50, 0x00,
	0x00, 0x00, 0x51, 0x00, 0x6f, 0x00, 0x53, 0x00, 0x20, 0x00, 0x52, 0x00, 0x53, 0x00, 0x56, 0x00,
	0x50, 0x00, 0x00, 0x00, 0x0c, 0x14, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x90, 0x00, 0x00, 0x00 };

/* Tests the libevt_record_free function
 * Returns 1 if successful or 0 if not
 */
int evt_test_record_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libevt_record_free(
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

#if defined( __GNUC__ ) && !defined( LIBEVT_DLL_IMPORT )

/* Tests the libevt_record_initialize function
 * Returns 1 if successful or 0 if not
 */
int evt_test_record_initialize(
     libevt_record_values_t *record_values )
{
	libcerror_error_t *error        = NULL;
	libevt_record_t *record         = NULL;
	int result                      = 0;

#if defined( HAVE_EVT_TEST_MEMORY )
	int number_of_malloc_fail_tests = 1;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test error cases
	 */
	result = libevt_record_initialize(
	          NULL,
	          NULL,
	          NULL,
	          record_values,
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

	record = (libevt_record_t *) 0x12345678UL;

	result = libevt_record_initialize(
	          &record,
	          NULL,
	          NULL,
	          record_values,
	          &error );

	record = NULL;

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libevt_record_initialize(
	          &record,
	          NULL,
	          NULL,
	          NULL,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "record",
	 record );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test regular case
	 */
	result = libevt_record_initialize(
	          &record,
	          NULL,
	          NULL,
	          record_values,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "record",
	 record );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevt_record_free(
	          &record,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "record",
	 record );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_EVT_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libevt_record_initialize with malloc failing
		 */
		evt_test_malloc_attempts_before_fail = test_number;

		result = libevt_record_initialize(
		          &record,
		          NULL,
		          NULL,
		          record_values,
		          &error );

		if( evt_test_malloc_attempts_before_fail != -1 )
		{
			evt_test_malloc_attempts_before_fail = -1;

			if( record != NULL )
			{
				libevt_record_free(
				 &record,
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
			 "record",
			 record );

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
		/* Test libevt_record_initialize with memset failing
		 */
		evt_test_memset_attempts_before_fail = test_number;

		result = libevt_record_initialize(
		          &record,
		          NULL,
		          NULL,
		          record_values,
		          &error );

		if( evt_test_memset_attempts_before_fail != -1 )
		{
			evt_test_memset_attempts_before_fail = -1;

			if( record != NULL )
			{
				libevt_record_free(
				 &record,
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
			 "record",
			 record );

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
	if( record != NULL )
	{
		libevt_record_free(
		 &record,
		 NULL );
	}
	return( 0 );
}

/* Tests the libevt_record_get_offset function
 * Returns 1 if successful or 0 if not
 */
int evt_test_record_get_offset(
     libevt_record_t *record )
{
	libcerror_error_t *error = NULL;
	off64_t offset           = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libevt_record_get_offset(
	          record,
	          &offset,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (off64_t) 48 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevt_record_get_offset(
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

	result = libevt_record_get_offset(
	          record,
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

/* Tests the libevt_record_get_identifier function
 * Returns 1 if successful or 0 if not
 */
int evt_test_record_get_identifier(
     libevt_record_t *record )
{
	libcerror_error_t *error      = NULL;
	uint32_t identifier           = 0;
	int result                    = 0;

	/* Test regular cases
	 */
	result = libevt_record_get_identifier(
	          record,
	          &identifier,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_EQUAL_UINT32(
	 "identifier",
	 identifier,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevt_record_get_identifier(
	          NULL,
	          &identifier,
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

	result = libevt_record_get_identifier(
	          record,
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

/* Tests the libevt_record_get_creation_time function
 * Returns 1 if successful or 0 if not
 */
int evt_test_record_get_creation_time(
     libevt_record_t *record )
{
	libcerror_error_t *error     = NULL;
	uint32_t posix_time          = 0;
	int result                   = 0;

	/* Test regular cases
	 */
	result = libevt_record_get_creation_time(
	          record,
	          &posix_time,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_EQUAL_UINT32(
	 "posix_time",
	 posix_time,
	 1289437817 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevt_record_get_creation_time(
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

	result = libevt_record_get_creation_time(
	          record,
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

/* Tests the libevt_record_get_written_time function
 * Returns 1 if successful or 0 if not
 */
int evt_test_record_get_written_time(
     libevt_record_t *record )
{
	libcerror_error_t *error     = NULL;
	uint32_t posix_time          = 0;
	int result                   = 0;

	/* Test regular cases
	 */
	result = libevt_record_get_written_time(
	          record,
	          &posix_time,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_EQUAL_UINT32(
	 "posix_time",
	 posix_time,
	 1289437817 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevt_record_get_written_time(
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

	result = libevt_record_get_written_time(
	          record,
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

/* Tests the libevt_record_get_event_identifier function
 * Returns 1 if successful or 0 if not
 */
int evt_test_record_get_event_identifier(
     libevt_record_t *record )
{
	libcerror_error_t *error             = NULL;
	uint32_t event_identifier            = 0;
	int result                           = 0;

	/* Test regular cases
	 */
	result = libevt_record_get_event_identifier(
	          record,
	          &event_identifier,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_EQUAL_UINT32(
	 "event_identifier",
	 event_identifier,
	 1073742824 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevt_record_get_event_identifier(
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

	result = libevt_record_get_event_identifier(
	          record,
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

/* Tests the libevt_record_get_event_type function
 * Returns 1 if successful or 0 if not
 */
int evt_test_record_get_event_type(
     libevt_record_t *record )
{
	libcerror_error_t *error     = NULL;
	uint16_t event_type          = 0;
	int result                   = 0;

	/* Test regular cases
	 */
	result = libevt_record_get_event_type(
	          record,
	          &event_type,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_EQUAL_UINT16(
	 "event_type",
	 event_type,
	 4 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevt_record_get_event_type(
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

	result = libevt_record_get_event_type(
	          record,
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

/* Tests the libevt_record_get_event_category function
 * Returns 1 if successful or 0 if not
 */
int evt_test_record_get_event_category(
     libevt_record_t *record )
{
	libcerror_error_t *error             = NULL;
	uint16_t event_category              = 0;
	int result                           = 0;

	/* Test regular cases
	 */
	result = libevt_record_get_event_category(
	          record,
	          &event_category,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_EQUAL_UINT16(
	 "event_category",
	 event_category,
	 0 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevt_record_get_event_category(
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

	result = libevt_record_get_event_category(
	          record,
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

/* Tests the libevt_record_get_utf8_source_name_size function
 * Returns 1 if successful or 0 if not
 */
int evt_test_record_get_utf8_source_name_size(
     libevt_record_t *record )
{
	libcerror_error_t *error            = NULL;
	size_t utf8_string_size             = 0;
	int result                          = 0;

	/* Test regular cases
	 */
	result = libevt_record_get_utf8_source_name_size(
	          record,
	          &utf8_string_size,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size",
	 utf8_string_size,
	 (size_t) 9 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevt_record_get_utf8_source_name_size(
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

	result = libevt_record_get_utf8_source_name_size(
	          record,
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

/* Tests the libevt_record_get_utf8_source_name function
 * Returns 1 if successful or 0 if not
 */
int evt_test_record_get_utf8_source_name(
     libevt_record_t *record )
{
	uint8_t utf8_string[ 32 ];

	uint8_t expected_utf8_string[ 9 ] = {
		'L', 'o', 'a', 'd', 'P', 'e', 'r', 'f', 0 };

	libcerror_error_t *error  = NULL;
	int result                = 0;

	/* Test regular cases
	 */
	result = libevt_record_get_utf8_source_name(
	          record,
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
	result = libevt_record_get_utf8_source_name(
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

	result = libevt_record_get_utf8_source_name(
	          record,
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

	result = libevt_record_get_utf8_source_name(
	          record,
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

	result = libevt_record_get_utf8_source_name(
	          record,
	          utf8_string,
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

/* Tests the libevt_record_get_utf16_source_name_size function
 * Returns 1 if successful or 0 if not
 */
int evt_test_record_get_utf16_source_name_size(
     libevt_record_t *record )
{
	libcerror_error_t *error = NULL;
	size_t utf16_string_size = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libevt_record_get_utf16_source_name_size(
	          record,
	          &utf16_string_size,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_EQUAL_SIZE(
	 "utf16_string_size",
	 utf16_string_size,
	 (size_t) 9 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevt_record_get_utf16_source_name_size(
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

	result = libevt_record_get_utf16_source_name_size(
	          record,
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

/* Tests the libevt_record_get_utf16_source_name function
 * Returns 1 if successful or 0 if not
 */
int evt_test_record_get_utf16_source_name(
     libevt_record_t *record )
{
	uint16_t utf16_string[ 32 ];

	uint16_t expected_utf16_string[ 9 ] = {
		'L', 'o', 'a', 'd', 'P', 'e', 'r', 'f', 0 };

	libcerror_error_t *error   = NULL;
	int result                 = 0;

	/* Test regular cases
	 */
	result = libevt_record_get_utf16_source_name(
	          record,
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
	result = libevt_record_get_utf16_source_name(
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

	result = libevt_record_get_utf16_source_name(
	          record,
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

	result = libevt_record_get_utf16_source_name(
	          record,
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

	result = libevt_record_get_utf16_source_name(
	          record,
	          utf16_string,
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

/* Tests the libevt_record_get_utf8_computer_name_size function
 * Returns 1 if successful or 0 if not
 */
int evt_test_record_get_utf8_computer_name_size(
     libevt_record_t *record )
{
	libcerror_error_t *error = NULL;
	size_t utf8_string_size  = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libevt_record_get_utf8_computer_name_size(
	          record,
	          &utf8_string_size,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size",
	 utf8_string_size,
	 (size_t) 15 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevt_record_get_utf8_computer_name_size(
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

	result = libevt_record_get_utf8_computer_name_size(
	          record,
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

/* Tests the libevt_record_get_utf8_computer_name function
 * Returns 1 if successful or 0 if not
 */
int evt_test_record_get_utf8_computer_name(
     libevt_record_t *record )
{
	uint8_t utf8_string[ 32 ];

	uint8_t expected_utf8_string[ 15 ] = {
		'W', 'K', 'S', '-', 'W', 'I', 'N', 'X', 'P', '3', '2', 'B', 'I', 'T', 0 };

	libcerror_error_t *error  = NULL;
	int result                = 0;

	/* Test regular cases
	 */
	result = libevt_record_get_utf8_computer_name(
	          record,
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
	result = libevt_record_get_utf8_computer_name(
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

	result = libevt_record_get_utf8_computer_name(
	          record,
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

	result = libevt_record_get_utf8_computer_name(
	          record,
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

	result = libevt_record_get_utf8_computer_name(
	          record,
	          utf8_string,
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

/* Tests the libevt_record_get_utf16_computer_name_size function
 * Returns 1 if successful or 0 if not
 */
int evt_test_record_get_utf16_computer_name_size(
     libevt_record_t *record )
{
	libcerror_error_t *error = NULL;
	size_t utf16_string_size = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libevt_record_get_utf16_computer_name_size(
	          record,
	          &utf16_string_size,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_EQUAL_SIZE(
	 "utf16_string_size",
	 utf16_string_size,
	 (size_t) 15 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevt_record_get_utf16_computer_name_size(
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

	result = libevt_record_get_utf16_computer_name_size(
	          record,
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

/* Tests the libevt_record_get_utf16_computer_name function
 * Returns 1 if successful or 0 if not
 */
int evt_test_record_get_utf16_computer_name(
     libevt_record_t *record )
{
	uint16_t utf16_string[ 32 ];

	uint16_t expected_utf16_string[ 15 ] = {
		'W', 'K', 'S', '-', 'W', 'I', 'N', 'X', 'P', '3', '2', 'B', 'I', 'T', 0 };

	libcerror_error_t *error   = NULL;
	int result                 = 0;

	/* Test regular cases
	 */
	result = libevt_record_get_utf16_computer_name(
	          record,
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
	result = libevt_record_get_utf16_computer_name(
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

	result = libevt_record_get_utf16_computer_name(
	          record,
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

	result = libevt_record_get_utf16_computer_name(
	          record,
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

	result = libevt_record_get_utf16_computer_name(
	          record,
	          utf16_string,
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

/* Tests the libevt_record_get_utf8_user_security_identifier_size function
 * Returns 1 if successful or 0 if not
 */
int evt_test_record_get_utf8_user_security_identifier_size(
     libevt_record_t *record )
{
	libcerror_error_t *error            = NULL;
	size_t utf8_string_size             = 0;
	int result                          = 0;

	/* Test regular cases
	 * The test data does not contain a user security identifier
	 */
	result = libevt_record_get_utf8_user_security_identifier_size(
	          record,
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
	result = libevt_record_get_utf8_user_security_identifier_size(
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libevt_record_get_utf8_user_security_identifier function
 * Returns 1 if successful or 0 if not
 */
int evt_test_record_get_utf8_user_security_identifier(
     libevt_record_t *record )
{
	uint8_t utf8_string[ 32 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 * The test data does not contain a user security identifier
	 */
	result = libevt_record_get_utf8_user_security_identifier(
	          record,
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
	result = libevt_record_get_utf8_user_security_identifier(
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libevt_record_get_utf16_user_security_identifier_size function
 * Returns 1 if successful or 0 if not
 */
int evt_test_record_get_utf16_user_security_identifier_size(
     libevt_record_t *record )
{
	libcerror_error_t *error = NULL;
	size_t utf16_string_size = 0;
	int result               = 0;

	/* Test regular cases
	 * The test data does not contain a user security identifier
	 */
	result = libevt_record_get_utf16_user_security_identifier_size(
	          record,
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
	result = libevt_record_get_utf16_user_security_identifier_size(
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libevt_record_get_utf16_user_security_identifier function
 * Returns 1 if successful or 0 if not
 */
int evt_test_record_get_utf16_user_security_identifier(
     libevt_record_t *record )
{
	uint16_t utf16_string[ 32 ];

	libcerror_error_t *error   = NULL;
	int result                 = 0;

	/* Test regular cases
	 * The test data does not contain a user security identifier
	 */
	result = libevt_record_get_utf16_user_security_identifier(
	          record,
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
	result = libevt_record_get_utf16_user_security_identifier(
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libevt_record_get_number_of_strings function
 * Returns 1 if successful or 0 if not
 */
int evt_test_record_get_number_of_strings(
     libevt_record_t *record )
{
	libcerror_error_t *error                = NULL;
	int number_of_strings                   = 0;
	int result                              = 0;

	/* Test regular cases
	 */
	result = libevt_record_get_number_of_strings(
	          record,
	          &number_of_strings,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "number_of_strings",
	 number_of_strings,
	 2 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevt_record_get_number_of_strings(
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

	result = libevt_record_get_number_of_strings(
	          record,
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

/* Tests the libevt_record_get_utf8_string_size function
 * Returns 1 if successful or 0 if not
 */
int evt_test_record_get_utf8_string_size(
     libevt_record_t *record )
{
	libcerror_error_t *error      = NULL;
	size_t utf8_string_size       = 0;
	int result                    = 0;

	/* Test regular cases
	 */
	result = libevt_record_get_utf8_string_size(
	          record,
	          0,
	          &utf8_string_size,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size",
	 utf8_string_size,
	 (size_t) 5 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevt_record_get_utf8_string_size(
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

	result = libevt_record_get_utf8_string_size(
	          record,
	          -1,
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

	result = libevt_record_get_utf8_string_size(
	          record,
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

	result = libevt_record_get_utf8_string_size(
	          record,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libevt_record_get_utf8_string function
 * Returns 1 if successful or 0 if not
 */
int evt_test_record_get_utf8_string(
     libevt_record_t *record )
{
	uint8_t utf8_string[ 32 ];

	uint8_t expected_utf8_string[ 5 ] = {
		'R', 'S', 'V', 'P', 0 };

	libcerror_error_t *error  = NULL;
	int result                = 0;

	/* Test regular cases
	 */
	result = libevt_record_get_utf8_string(
	          record,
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
	          expected_utf8_string,
	          5 );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libevt_record_get_utf8_string(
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

	result = libevt_record_get_utf8_string(
	          record,
	          -1,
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

	result = libevt_record_get_utf8_string(
	          record,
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

	result = libevt_record_get_utf8_string(
	          record,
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

	result = libevt_record_get_utf8_string(
	          record,
	          0,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libevt_record_get_utf16_string_size function
 * Returns 1 if successful or 0 if not
 */
int evt_test_record_get_utf16_string_size(
     libevt_record_t *record )
{
	libcerror_error_t *error       = NULL;
	size_t utf16_string_size       = 0;
	int result                     = 0;

	/* Test regular cases
	 */
	result = libevt_record_get_utf16_string_size(
	          record,
	          0,
	          &utf16_string_size,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_EQUAL_SIZE(
	 "utf16_string_size",
	 utf16_string_size,
	 (size_t) 5 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevt_record_get_utf16_string_size(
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

	result = libevt_record_get_utf16_string_size(
	          record,
	          -1,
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

	result = libevt_record_get_utf16_string_size(
	          record,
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

	result = libevt_record_get_utf16_string_size(
	          record,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libevt_record_get_utf16_string function
 * Returns 1 if successful or 0 if not
 */
int evt_test_record_get_utf16_string(
     libevt_record_t *record )
{
	uint16_t utf16_string[ 32 ];

	uint16_t expected_utf16_string[ 5 ] = {
		'R', 'S', 'V', 'P', 0 };

	libcerror_error_t *error   = NULL;
	int result                 = 0;

	/* Test regular cases
	 */
	result = libevt_record_get_utf16_string(
	          record,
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
	          expected_utf16_string,
	          10 );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libevt_record_get_utf16_string(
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

	result = libevt_record_get_utf16_string(
	          record,
	          -1,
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

	result = libevt_record_get_utf16_string(
	          record,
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

	result = libevt_record_get_utf16_string(
	          record,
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

	result = libevt_record_get_utf16_string(
	          record,
	          0,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libevt_record_get_data_size function
 * Returns 1 if successful or 0 if not
 */
int evt_test_record_get_data_size(
     libevt_record_t *record )
{
	libcerror_error_t *error = NULL;
	size_t data_size         = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libevt_record_get_data_size(
	          record,
	          &data_size,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_EQUAL_SIZE(
	 "data_size",
	 data_size,
	 (size_t) 4 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevt_record_get_data_size(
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

	result = libevt_record_get_data_size(
	          record,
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

/* Tests the libevt_record_get_data function
 * Returns 1 if successful or 0 if not
 */
int evt_test_record_get_data(
     libevt_record_t *record )
{
	uint8_t data[ 32 ];

	uint8_t expected_data[ 4 ] = {
		0x0c, 0x14, 0x00, 0x00 };

	libcerror_error_t *error   = NULL;
	int result                 = 0;

	/* Test regular cases
	 */
	result = libevt_record_get_data(
	          record,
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
	result = libevt_record_get_data(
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

	result = libevt_record_get_data(
	          record,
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

	result = libevt_record_get_data(
	          record,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests user security identifier getters when SID is present
 * Returns 1 if successful or 0 if not
 */
int evt_test_record_user_security_identifier_present(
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

	uint8_t utf8_string[ 32 ];
	uint16_t utf16_string[ 32 ];

	libcerror_error_t *error              = NULL;
	libevt_record_t *record               = NULL;
	libevt_record_values_t *record_values = NULL;
	size_t string_size                    = 0;
	int result                            = 0;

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
	          156,
	          1,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libevt_record_initialize(
	          &record,
	          NULL,
	          NULL,
	          record_values,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libevt_record_get_utf8_user_security_identifier_size(
	          record,
	          &string_size,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_EQUAL_SIZE(
	 "string_size",
	 string_size,
	 (size_t) 9 );

	result = libevt_record_get_utf8_user_security_identifier_size(
	          record,
	          NULL,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libevt_record_get_utf8_user_security_identifier(
	          record,
	          utf8_string,
	          32,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libevt_record_get_utf8_user_security_identifier(
	          record,
	          utf8_string,
	          2,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libevt_record_get_utf16_user_security_identifier_size(
	          record,
	          &string_size,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_EQUAL_SIZE(
	 "string_size",
	 string_size,
	 (size_t) 9 );

	result = libevt_record_get_utf16_user_security_identifier_size(
	          record,
	          NULL,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libevt_record_get_utf16_user_security_identifier(
	          record,
	          utf16_string,
	          32,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libevt_record_get_utf16_user_security_identifier(
	          record,
	          utf16_string,
	          2,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libevt_record_free(
	          &record,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libevt_record_values_free(
	          &record_values,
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
	if( record != NULL )
	{
		libevt_record_free(
		 &record,
		 NULL );
	}
	if( record_values != NULL )
	{
		libevt_record_values_free(
		 &record_values,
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

	libcerror_error_t *error         = NULL;
	libevt_record_t *record          = NULL;
	libevt_record_values_t *record_values = NULL;
	int result                       = 0;

	/* Initialize record values for the tests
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

	EVT_TEST_RUN_WITH_ARGS(
	 "libevt_record_initialize",
	 evt_test_record_initialize,
	 record_values );
#endif /* defined( __GNUC__ ) && !defined( LIBEVT_DLL_IMPORT ) */

	EVT_TEST_RUN(
	 "libevt_record_free",
	 evt_test_record_free );

#if defined( __GNUC__ ) && !defined( LIBEVT_DLL_IMPORT )

	result = libevt_record_values_read_event(
	          record_values,
	          evt_test_record_data1,
	          144,
	          1,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	record_values->offset = 48;

	/* Initialize record for the getter tests
	 */
	result = libevt_record_initialize(
	          &record,
	          NULL,
	          NULL,
	          record_values,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "record",
	 record );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EVT_TEST_RUN_WITH_ARGS(
	 "libevt_record_get_offset",
	 evt_test_record_get_offset,
	 record );

	EVT_TEST_RUN_WITH_ARGS(
	 "libevt_record_get_identifier",
	 evt_test_record_get_identifier,
	 record );

	EVT_TEST_RUN_WITH_ARGS(
	 "libevt_record_get_creation_time",
	 evt_test_record_get_creation_time,
	 record );

	EVT_TEST_RUN_WITH_ARGS(
	 "libevt_record_get_written_time",
	 evt_test_record_get_written_time,
	 record );

	EVT_TEST_RUN_WITH_ARGS(
	 "libevt_record_get_event_identifier",
	 evt_test_record_get_event_identifier,
	 record );

	EVT_TEST_RUN_WITH_ARGS(
	 "libevt_record_get_event_type",
	 evt_test_record_get_event_type,
	 record );

	EVT_TEST_RUN_WITH_ARGS(
	 "libevt_record_get_event_category",
	 evt_test_record_get_event_category,
	 record );

	EVT_TEST_RUN_WITH_ARGS(
	 "libevt_record_get_utf8_source_name_size",
	 evt_test_record_get_utf8_source_name_size,
	 record );

	EVT_TEST_RUN_WITH_ARGS(
	 "libevt_record_get_utf8_source_name",
	 evt_test_record_get_utf8_source_name,
	 record );

	EVT_TEST_RUN_WITH_ARGS(
	 "libevt_record_get_utf16_source_name_size",
	 evt_test_record_get_utf16_source_name_size,
	 record );

	EVT_TEST_RUN_WITH_ARGS(
	 "libevt_record_get_utf16_source_name",
	 evt_test_record_get_utf16_source_name,
	 record );

	EVT_TEST_RUN_WITH_ARGS(
	 "libevt_record_get_utf8_computer_name_size",
	 evt_test_record_get_utf8_computer_name_size,
	 record );

	EVT_TEST_RUN_WITH_ARGS(
	 "libevt_record_get_utf8_computer_name",
	 evt_test_record_get_utf8_computer_name,
	 record );

	EVT_TEST_RUN_WITH_ARGS(
	 "libevt_record_get_utf16_computer_name_size",
	 evt_test_record_get_utf16_computer_name_size,
	 record );

	EVT_TEST_RUN_WITH_ARGS(
	 "libevt_record_get_utf16_computer_name",
	 evt_test_record_get_utf16_computer_name,
	 record );

	EVT_TEST_RUN_WITH_ARGS(
	 "libevt_record_get_utf8_user_security_identifier_size",
	 evt_test_record_get_utf8_user_security_identifier_size,
	 record );

	EVT_TEST_RUN_WITH_ARGS(
	 "libevt_record_get_utf8_user_security_identifier",
	 evt_test_record_get_utf8_user_security_identifier,
	 record );

	EVT_TEST_RUN_WITH_ARGS(
	 "libevt_record_get_utf16_user_security_identifier_size",
	 evt_test_record_get_utf16_user_security_identifier_size,
	 record );

	EVT_TEST_RUN_WITH_ARGS(
	 "libevt_record_get_utf16_user_security_identifier",
	 evt_test_record_get_utf16_user_security_identifier,
	 record );

	EVT_TEST_RUN_WITH_ARGS(
	 "libevt_record_get_number_of_strings",
	 evt_test_record_get_number_of_strings,
	 record );

	EVT_TEST_RUN_WITH_ARGS(
	 "libevt_record_get_utf8_string_size",
	 evt_test_record_get_utf8_string_size,
	 record );

	EVT_TEST_RUN_WITH_ARGS(
	 "libevt_record_get_utf8_string",
	 evt_test_record_get_utf8_string,
	 record );

	EVT_TEST_RUN_WITH_ARGS(
	 "libevt_record_get_utf16_string_size",
	 evt_test_record_get_utf16_string_size,
	 record );

	EVT_TEST_RUN_WITH_ARGS(
	 "libevt_record_get_utf16_string",
	 evt_test_record_get_utf16_string,
	 record );

	EVT_TEST_RUN_WITH_ARGS(
	 "libevt_record_get_data_size",
	 evt_test_record_get_data_size,
	 record );

	EVT_TEST_RUN_WITH_ARGS(
	 "libevt_record_get_data",
	 evt_test_record_get_data,
	 record );

	/* Clean up
	 */
	result = libevt_record_free(
	          &record,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "record",
	 record );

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

	EVT_TEST_RUN(
	 "libevt_record_user_security_identifier_present",
	 evt_test_record_user_security_identifier_present );

#endif /* defined( __GNUC__ ) && !defined( LIBEVT_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
