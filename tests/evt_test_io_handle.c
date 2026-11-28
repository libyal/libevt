/*
 * Library io_handle type test program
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

#include "evt_test_functions.h"
#include "evt_test_libbfio.h"
#include "evt_test_libcerror.h"
#include "evt_test_libevt.h"
#include "evt_test_macros.h"
#include "evt_test_memory.h"
#include "evt_test_unused.h"

#include "../libevt/libevt_definitions.h"
#include "../libevt/libevt_io_handle.h"

/* Test data containing the file header, an event record and an end-of-file record
 */
uint8_t evt_test_io_handle_data1[ 232 ] = {
	0x30, 0x00, 0x00, 0x00, 0x4c, 0x66, 0x4c, 0x65, 0x01, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00,
	0x30, 0x00, 0x00, 0x00, 0x38, 0xe5, 0x0a, 0x00, 0x1b, 0x0f, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x0b, 0x00, 0x09, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x30, 0x00, 0x00, 0x00,
	0x90, 0x00, 0x00, 0x00, 0x4c, 0x66, 0x4c, 0x65, 0x01, 0x00, 0x00, 0x00, 0x79, 0x42, 0xdb, 0x4c,
	0x79, 0x42, 0xdb, 0x4c, 0xe8, 0x03, 0x00, 0x40, 0x04, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x68, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x68, 0x00, 0x00, 0x00,
	0x04, 0x00, 0x00, 0x00, 0x84, 0x00, 0x00, 0x00, 0x4c, 0x00, 0x6f, 0x00, 0x61, 0x00, 0x64, 0x00,
	0x50, 0x00, 0x65, 0x00, 0x72, 0x00, 0x66, 0x00, 0x00, 0x00, 0x57, 0x00, 0x4b, 0x00, 0x53, 0x00,
	0x2d, 0x00, 0x57, 0x00, 0x49, 0x00, 0x4e, 0x00, 0x58, 0x00, 0x50, 0x00, 0x33, 0x00, 0x32, 0x00,
	0x42, 0x00, 0x49, 0x00, 0x54, 0x00, 0x00, 0x00, 0x52, 0x00, 0x53, 0x00, 0x56, 0x00, 0x50, 0x00,
	0x00, 0x00, 0x51, 0x00, 0x6f, 0x00, 0x53, 0x00, 0x20, 0x00, 0x52, 0x00, 0x53, 0x00, 0x56, 0x00,
	0x50, 0x00, 0x00, 0x00, 0x0c, 0x14, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x90, 0x00, 0x00, 0x00,
	0x28, 0x00, 0x00, 0x00, 0x11, 0x11, 0x11, 0x11, 0x22, 0x22, 0x22, 0x22, 0x33, 0x33, 0x33, 0x33,
	0x44, 0x44, 0x44, 0x44, 0x30, 0x00, 0x00, 0x00, 0xe0, 0xea, 0x02, 0x00, 0x83, 0x03, 0x00, 0x00,
	0x01, 0x00, 0x00, 0x00, 0x28, 0x00, 0x00, 0x00 };

#if defined( __GNUC__ ) && !defined( LIBEVT_DLL_IMPORT )

/* Tests the libevt_io_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int evt_test_io_handle_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	libevt_io_handle_t *io_handle   = NULL;
	int result                      = 0;

#if defined( HAVE_EVT_TEST_MEMORY )
	int number_of_malloc_fail_tests = 1;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = libevt_io_handle_initialize(
	          &io_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevt_io_handle_free(
	          &io_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevt_io_handle_initialize(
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

	io_handle = (libevt_io_handle_t *) 0x12345678UL;

	result = libevt_io_handle_initialize(
	          &io_handle,
	          &error );

	io_handle = NULL;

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
		/* Test libevt_io_handle_initialize with malloc failing
		 */
		evt_test_malloc_attempts_before_fail = test_number;

		result = libevt_io_handle_initialize(
		          &io_handle,
		          &error );

		if( evt_test_malloc_attempts_before_fail != -1 )
		{
			evt_test_malloc_attempts_before_fail = -1;

			if( io_handle != NULL )
			{
				libevt_io_handle_free(
				 &io_handle,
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
			 "io_handle",
			 io_handle );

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
		/* Test libevt_io_handle_initialize with memset failing
		 */
		evt_test_memset_attempts_before_fail = test_number;

		result = libevt_io_handle_initialize(
		          &io_handle,
		          &error );

		if( evt_test_memset_attempts_before_fail != -1 )
		{
			evt_test_memset_attempts_before_fail = -1;

			if( io_handle != NULL )
			{
				libevt_io_handle_free(
				 &io_handle,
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
			 "io_handle",
			 io_handle );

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
	if( io_handle != NULL )
	{
		libevt_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libevt_io_handle_free function
 * Returns 1 if successful or 0 if not
 */
int evt_test_io_handle_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libevt_io_handle_free(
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

/* Tests the libevt_io_handle_clear function
 * Returns 1 if successful or 0 if not
 */
int evt_test_io_handle_clear(
     void )
{
	libcerror_error_t *error      = NULL;
	libevt_io_handle_t *io_handle = NULL;
	int result                    = 0;

	/* Initialize test
	 */
	result = libevt_io_handle_initialize(
	          &io_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libevt_io_handle_clear(
	          io_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevt_io_handle_clear(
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

#if defined( HAVE_EVT_TEST_MEMORY )

	/* Test libevt_io_handle_clear with memset failing
	 */
	evt_test_memset_attempts_before_fail = 0;

	result = libevt_io_handle_clear(
	          io_handle,
	          &error );

	if( evt_test_memset_attempts_before_fail != -1 )
	{
		evt_test_memset_attempts_before_fail = -1;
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

	/* Clean up
	 */
	result = libevt_io_handle_free(
	          &io_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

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
	if( io_handle != NULL )
	{
		libevt_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libevt_io_handle_read_records function
 * Returns 1 if successful or 0 if not
 */
int evt_test_io_handle_read_records(
     void )
{
	libcerror_error_t *error        = NULL;
	libevt_io_handle_t *io_handle   = NULL;
	libfdata_list_t *records_list   = NULL;
	libbfio_handle_t *file_io_handle = NULL;
	off64_t last_record_offset      = 0;
	int number_of_elements = 0;
	int result                  = 0;

	/* Test error cases
	 */
	result = libevt_io_handle_read_records(
	          NULL,
	          NULL,
	          48,
	          48,
	          NULL,
	          &last_record_offset,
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

	result = libevt_io_handle_initialize(
	          &io_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevt_io_handle_read_records(
	          io_handle,
	          NULL,
	          0,
	          48,
	          NULL,
	          &last_record_offset,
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

	result = libfdata_list_initialize(
	          &records_list,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          0,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "records_list",
	 records_list );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevt_io_handle_read_records(
	          io_handle,
	          NULL,
	          48,
	          48,
	          records_list,
	          &last_record_offset,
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

	/* Test error case where first record offset is out of bounds and
	 * the last record offset pointer is invalid
	 */
	result = libevt_io_handle_read_records(
	          io_handle,
	          NULL,
	          48,
	          48,
	          records_list,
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

	/* Test regular case
	 */
	result = evt_test_open_file_io_handle(
	          &file_io_handle,
	          evt_test_io_handle_data1,
	          sizeof( evt_test_io_handle_data1 ),
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	io_handle->file_size = (size64_t) sizeof( evt_test_io_handle_data1 );

	result = libevt_io_handle_read_records(
	          io_handle,
	          file_io_handle,
	          48,
	          192,
	          records_list,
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

	result = libevt_io_handle_read_records(
	          io_handle,
	          file_io_handle,
	          48,
	          192,
	          records_list,
	          &last_record_offset,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EVT_TEST_ASSERT_EQUAL_INT64(
	 "last_record_offset",
	 (int64_t) last_record_offset,
	 (int64_t) sizeof( evt_test_io_handle_data1 ) );

	result = libfdata_list_get_number_of_elements(
	          records_list,
	          &number_of_elements,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "number_of_elements",
	 number_of_elements,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test out-of-range error case
	 */
	result = libevt_io_handle_read_records(
	          io_handle,
	          file_io_handle,
	          (uint32_t) sizeof( evt_test_io_handle_data1 ),
	          192,
	          records_list,
	          &last_record_offset,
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

	/* Clean up test data
	 */
	result = evt_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_list_free(
	          &records_list,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevt_io_handle_free(
	          &io_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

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
	if( records_list != NULL )
	{
		libfdata_list_free(
		 &records_list,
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

/* Tests the libevt_io_handle_end_of_file_record_scan function
 * Returns 1 if successful or 0 if not
 */
int evt_test_io_handle_end_of_file_record_scan(
     void )
{
	libcerror_error_t *error        = NULL;
	libevt_io_handle_t *io_handle   = NULL;
	libbfio_handle_t *file_io_handle = NULL;
	uint32_t first_record_offset    = 48;
	uint32_t end_of_file_offset     = 48;
	int result                  = 0;

	/* Test error cases
	 */
	result = libevt_io_handle_end_of_file_record_scan(
	          NULL,
	          NULL,
	          &first_record_offset,
	          &end_of_file_offset,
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

	result = libevt_io_handle_initialize(
	          &io_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevt_io_handle_end_of_file_record_scan(
	          io_handle,
	          NULL,
	          NULL,
	          &end_of_file_offset,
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

	result = libevt_io_handle_end_of_file_record_scan(
	          io_handle,
	          NULL,
	          &first_record_offset,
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

	/* Test regular case where the end-of-file record is in range
	 */
	result = evt_test_open_file_io_handle(
	          &file_io_handle,
	          evt_test_io_handle_data1,
	          sizeof( evt_test_io_handle_data1 ),
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	io_handle->file_size = (size64_t) sizeof( evt_test_io_handle_data1 );

	first_record_offset  = 48;
	end_of_file_offset   = 0;

	result = libevt_io_handle_end_of_file_record_scan(
	          io_handle,
	          file_io_handle,
	          &first_record_offset,
	          &end_of_file_offset,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EVT_TEST_ASSERT_EQUAL_UINT32(
	 "end_of_file_offset",
	 end_of_file_offset,
	 192 );

	/* Test regular case where no end-of-file record is found
	 */
	io_handle->file_size = 48;

	first_record_offset  = 48;
	end_of_file_offset   = 48;

	result = libevt_io_handle_end_of_file_record_scan(
	          io_handle,
	          file_io_handle,
	          &first_record_offset,
	          &end_of_file_offset,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up test data
	 */
	result = evt_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevt_io_handle_free(
	          &io_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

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
	if( io_handle != NULL )
	{
		libevt_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libevt_io_handle_event_record_scan function
 * Returns 1 if successful or 0 if not
 */
int evt_test_io_handle_event_record_scan(
     void )
{
	libcerror_error_t *error        = NULL;
	libevt_io_handle_t *io_handle   = NULL;
	libfdata_list_t *recovered_records_list = NULL;
	libbfio_handle_t *file_io_handle = NULL;
	int number_of_elements = 0;
	int result                  = 0;

	/* Test error cases
	 */
	result = libevt_io_handle_event_record_scan(
	          NULL,
	          NULL,
	          48,
	          184,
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

	result = libevt_io_handle_initialize(
	          &io_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevt_io_handle_event_record_scan(
	          io_handle,
	          NULL,
	          -1,
	          184,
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

	result = libfdata_list_initialize(
	          &recovered_records_list,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          0,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "recovered_records_list",
	 recovered_records_list );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular case
	 */
	result = evt_test_open_file_io_handle(
	          &file_io_handle,
	          evt_test_io_handle_data1,
	          sizeof( evt_test_io_handle_data1 ),
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	io_handle->file_size = (size64_t) sizeof( evt_test_io_handle_data1 );

	result = libevt_io_handle_event_record_scan(
	          io_handle,
	          file_io_handle,
	          48,
	          184,
	          recovered_records_list,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_list_get_number_of_elements(
	          recovered_records_list,
	          &number_of_elements,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "number_of_elements",
	 number_of_elements,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up test data
	 */
	result = evt_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_list_free(
	          &recovered_records_list,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevt_io_handle_free(
	          &io_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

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
	if( recovered_records_list != NULL )
	{
		libfdata_list_free(
		 &recovered_records_list,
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

/* Tests the libevt_io_handle_recover_records function
 * Returns 1 if successful or 0 if not
 */
int evt_test_io_handle_recover_records(
     void )
{
	libcerror_error_t *error        = NULL;
	libevt_io_handle_t *io_handle   = NULL;
	libfdata_list_t *records_list   = NULL;
	libfdata_list_t *recovered_records_list = NULL;
	libbfio_handle_t *file_io_handle = NULL;
	int number_of_elements = 0;
	int result                  = 0;

	/* Initialize test handles
	 */
	result = libevt_io_handle_initialize(
	          &io_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_list_initialize(
	          &records_list,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          0,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "records_list",
	 records_list );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_list_initialize(
	          &recovered_records_list,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          0,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "recovered_records_list",
	 recovered_records_list );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevt_io_handle_recover_records(
	          NULL,
	          NULL,
	          48,
	          48,
	          48,
	          records_list,
	          recovered_records_list,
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

	/* Test regular case where no records can be recovered
	 */
	result = evt_test_open_file_io_handle(
	          &file_io_handle,
	          evt_test_io_handle_data1,
	          sizeof( evt_test_io_handle_data1 ),
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	io_handle->file_size = 48;

	result = libevt_io_handle_recover_records(
	          io_handle,
	          file_io_handle,
	          48,
	          48,
	          48,
	          records_list,
	          recovered_records_list,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "flags",
	 ( (io_handle->flags & LIBEVT_IO_HANDLE_FLAG_IS_CORRUPTED) != 0 ),
	 1 );

	/* Clean up test data
	 */
	result = evt_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = evt_test_open_file_io_handle(
	          &file_io_handle,
	          evt_test_io_handle_data1,
	          sizeof( evt_test_io_handle_data1 ),
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	io_handle->file_size = (size64_t) sizeof( evt_test_io_handle_data1 );

	/* Test regular case where records can be recovered
	 */
	result = libevt_io_handle_recover_records(
	          io_handle,
	          file_io_handle,
	          48,
	          192,
	          48,
	          records_list,
	          recovered_records_list,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_list_get_number_of_elements(
	          records_list,
	          &number_of_elements,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "number_of_elements",
	 number_of_elements,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "flags",
	 ( (io_handle->flags & LIBEVT_IO_HANDLE_FLAG_IS_CORRUPTED) != 0 ),
	 1 );

	/* Clean up test data
	 */
	result = evt_test_close_file_io_handle(
	          &file_io_handle,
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
	result = libfdata_list_free(
	          &recovered_records_list,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_list_free(
	          &records_list,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevt_io_handle_free(
	          &io_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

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
	if( recovered_records_list != NULL )
	{
		libfdata_list_free(
		 &recovered_records_list,
		 NULL );
	}
	if( records_list != NULL )
	{
		libfdata_list_free(
		 &records_list,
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
	 "libevt_io_handle_initialize",
	 evt_test_io_handle_initialize );

	EVT_TEST_RUN(
	 "libevt_io_handle_free",
	 evt_test_io_handle_free );

	EVT_TEST_RUN(
	 "libevt_io_handle_clear",
	 evt_test_io_handle_clear );

	EVT_TEST_RUN(
	 "libevt_io_handle_read_records",
	 evt_test_io_handle_read_records );

	EVT_TEST_RUN(
	 "libevt_io_handle_end_of_file_record_scan",
	 evt_test_io_handle_end_of_file_record_scan );

	EVT_TEST_RUN(
	 "libevt_io_handle_event_record_scan",
	 evt_test_io_handle_event_record_scan );

	EVT_TEST_RUN(
	 "libevt_io_handle_recover_records",
	 evt_test_io_handle_recover_records );

#endif /* defined( __GNUC__ ) && !defined( LIBEVT_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBEVT_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif /* defined( __GNUC__ ) && !defined( LIBEVT_DLL_IMPORT ) */
}

