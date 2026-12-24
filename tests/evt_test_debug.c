/*
 * Debug functions test program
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
#include <memory.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "evt_test_libbfio.h"
#include "evt_test_libcerror.h"
#include "evt_test_libevt.h"
#include "evt_test_libfdatetime.h"
#include "evt_test_libuna.h"
#include "evt_test_macros.h"
#include "evt_test_unused.h"

#include "../libevt/libevt_debug.h"

#if defined( __GNUC__ ) && !defined( LIBEVT_DLL_IMPORT )

#if defined( HAVE_DEBUG_OUTPUT )

/* Test data containing a POSIX time value
 */
uint8_t evt_test_debug_posix_time_data1[ 4 ] = {
	0x79, 0x42, 0xdb, 0x4c };

/* Test data containing a security identifier value
 * Consists of a revision, the number of sub-authorities, the identifier authority and 1 sub-authority
 */
uint8_t evt_test_debug_security_identifier_data1[ 12 ] = {
	0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x05, 0x20, 0x00, 0x00, 0x00 };

/* Test data containing an UTF-16 string value
 * Consists of the UTF-16 formatted string: test
 */
uint8_t evt_test_debug_utf16_string_data1[ 8 ] = {
	0x74, 0x00, 0x65, 0x00, 0x73, 0x00, 0x74, 0x00 };

/* Tests the libevt_debug_print_file_flags function
 * Returns 1 if successful or 0 if not
 */
int evt_test_debug_print_file_flags(
      void )
{
	/* Test invocation of function only
	 */
	libevt_debug_print_file_flags( 0x00000000UL );
	libevt_debug_print_file_flags( LIBEVT_FILE_FLAG_IS_DIRTY );
	libevt_debug_print_file_flags( LIBEVT_FILE_FLAG_HAS_WRAPPED );
	libevt_debug_print_file_flags( LIBEVT_FILE_FLAG_IS_FULL );
	libevt_debug_print_file_flags( LIBEVT_FILE_FLAG_ARCHIVE );
	libevt_debug_print_file_flags(
	 LIBEVT_FILE_FLAG_IS_DIRTY
	 | LIBEVT_FILE_FLAG_HAS_WRAPPED
	 | LIBEVT_FILE_FLAG_IS_FULL
	 | LIBEVT_FILE_FLAG_ARCHIVE );

	return( 1 );
}

/* Tests the libevt_debug_print_event_identifier_severity function
 * Returns 1 if successful or 0 if not
 */
int evt_test_debug_print_event_identifier_severity(
      void )
{
	/* Test invocation of function only
	 */
	libevt_debug_print_event_identifier_severity( 0x00000000UL );
	libevt_debug_print_event_identifier_severity( 0x40000000UL );
	libevt_debug_print_event_identifier_severity( 0x80000000UL );
	libevt_debug_print_event_identifier_severity( 0xc0000000UL );

	return( 1 );
}

/* Tests the libevt_debug_print_event_type function
 * Returns 1 if successful or 0 if not
 */
int evt_test_debug_print_event_type(
      void )
{
	/* Test invocation of function only
	 */
	libevt_debug_print_event_type( LIBEVT_EVENT_TYPE_ERROR );
	libevt_debug_print_event_type( LIBEVT_EVENT_TYPE_WARNING );
	libevt_debug_print_event_type( LIBEVT_EVENT_TYPE_INFORMATION );
	libevt_debug_print_event_type( LIBEVT_EVENT_TYPE_AUDIT_SUCCESS );
	libevt_debug_print_event_type( LIBEVT_EVENT_TYPE_AUDIT_FAILURE );
	libevt_debug_print_event_type( 0xffff );

	return( 1 );
}

/* Tests the libevt_debug_print_posix_time_value function
 * Returns 1 if successful or 0 if not
 */
int evt_test_debug_print_posix_time_value(
      void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libevt_debug_print_posix_time_value(
	          "test_function",
	          "test value",
	          NULL,
	          4,
	          LIBFDATETIME_ENDIAN_LITTLE,
	          LIBFDATETIME_POSIX_TIME_VALUE_TYPE_SECONDS_32BIT_SIGNED,
	          LIBFDATETIME_STRING_FORMAT_TYPE_CTIME | LIBFDATETIME_STRING_FORMAT_FLAG_DATE_TIME,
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
	result = libevt_debug_print_posix_time_value(
	          "test_function",
	          "test value",
	          evt_test_debug_posix_time_data1,
	          4,
	          LIBFDATETIME_ENDIAN_LITTLE,
	          LIBFDATETIME_POSIX_TIME_VALUE_TYPE_SECONDS_32BIT_SIGNED,
	          LIBFDATETIME_STRING_FORMAT_TYPE_CTIME | LIBFDATETIME_STRING_FORMAT_FLAG_DATE_TIME,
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

/* Tests the libevt_debug_print_security_identifier_value function
 * Returns 1 if successful or 0 if not
 */
int evt_test_debug_print_security_identifier_value(
      void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libevt_debug_print_security_identifier_value(
	          "test_function",
	          "test value",
	          NULL,
	          0,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevt_debug_print_security_identifier_value(
	          "test_function",
	          "test value",
	          evt_test_debug_security_identifier_data1,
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

	/* Test regular cases
	 */
	result = libevt_debug_print_security_identifier_value(
	          "test_function",
	          "test value",
	          evt_test_debug_security_identifier_data1,
	          sizeof( evt_test_debug_security_identifier_data1 ),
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

/* Tests the libevt_debug_print_utf16_string_value function
 * Returns 1 if successful or 0 if not
 */
int evt_test_debug_print_utf16_string_value(
      void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libevt_debug_print_utf16_string_value(
	          "test_function",
	          "test value",
	          NULL,
	          0,
	          LIBUNA_ENDIAN_LITTLE,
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
	result = libevt_debug_print_utf16_string_value(
	          "test_function",
	          "test value",
	          evt_test_debug_utf16_string_data1,
	          sizeof( evt_test_debug_utf16_string_data1 ),
	          LIBUNA_ENDIAN_LITTLE,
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

/* Tests the libevt_debug_print_read_offsets function
 * Returns 1 if successful or 0 if not
 */
int evt_test_debug_print_read_offsets(
      void )
{
	uint8_t buffer[ 4 ];

	libcerror_error_t *error         = NULL;
	libbfio_handle_t *file_io_handle = NULL;
	ssize_t read_count               = 0;
	int result                       = 0;

	/* Test error cases
	 */
	result = libevt_debug_print_read_offsets(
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
	result = libbfio_memory_range_initialize(
	          &file_io_handle,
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

	result = libbfio_memory_range_set(
	          file_io_handle,
	          evt_test_debug_posix_time_data1,
	          sizeof( evt_test_debug_posix_time_data1 ),
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_handle_open(
	          file_io_handle,
	          LIBBFIO_OPEN_READ,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_handle_set_track_offsets_read(
	          file_io_handle,
	          1,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = libbfio_handle_read_buffer(
	              file_io_handle,
	              buffer,
	              sizeof( buffer ),
	              &error );

	EVT_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) sizeof( buffer ) );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevt_debug_print_read_offsets(
	          file_io_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "file_io_handle",
	 file_io_handle );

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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_DEBUG_OUTPUT ) */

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
#if defined( HAVE_DEBUG_OUTPUT )
	EVT_TEST_RUN(
	 "libevt_debug_print_file_flags",
	 evt_test_debug_print_file_flags );

	EVT_TEST_RUN(
	 "libevt_debug_print_event_identifier_severity",
	 evt_test_debug_print_event_identifier_severity );

	EVT_TEST_RUN(
	 "libevt_debug_print_event_type",
	 evt_test_debug_print_event_type );

	EVT_TEST_RUN(
	 "libevt_debug_print_posix_time_value",
	 evt_test_debug_print_posix_time_value );

	EVT_TEST_RUN(
	 "libevt_debug_print_security_identifier_value",
	 evt_test_debug_print_security_identifier_value );

	EVT_TEST_RUN(
	 "libevt_debug_print_utf16_string_value",
	 evt_test_debug_print_utf16_string_value );

	EVT_TEST_RUN(
	 "libevt_debug_print_read_offsets",
	 evt_test_debug_print_read_offsets );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
#else
	return( EXIT_SUCCESS );
#endif /* defined( HAVE_DEBUG_OUTPUT ) */
#else
	return( EXIT_SUCCESS );
#endif /* defined( __GNUC__ ) && !defined( LIBEVT_DLL_IMPORT ) */
}
