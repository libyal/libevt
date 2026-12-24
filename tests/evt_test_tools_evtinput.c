/*
 * Tools evtinput functions test program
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
#include <system_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "evt_test_libcerror.h"
#include "evt_test_macros.h"
#include "evt_test_unused.h"

#include "../evttools/evtinput.h"

/* Tests the evtinput_determine_event_log_type function
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_evtinput_determine_event_log_type(
      void )
{
	libcerror_error_t *error  = NULL;
	int event_log_type        = 0;
	int result                = 0;

	/* Test error cases
	 */
	result = evtinput_determine_event_log_type(
	          NULL,
	          &event_log_type,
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

	result = evtinput_determine_event_log_type(
	          _SYSTEM_STRING( "system" ),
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
	result = evtinput_determine_event_log_type(
	          _SYSTEM_STRING( "system" ),
	          &event_log_type,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "event_log_type",
	 event_log_type,
	 EVTTOOLS_EVENT_LOG_TYPE_SYSTEM );

	result = evtinput_determine_event_log_type(
	          _SYSTEM_STRING( "SYSTEM" ),
	          &event_log_type,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "event_log_type",
	 event_log_type,
	 EVTTOOLS_EVENT_LOG_TYPE_SYSTEM );

	result = evtinput_determine_event_log_type(
	          _SYSTEM_STRING( "security" ),
	          &event_log_type,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "event_log_type",
	 event_log_type,
	 EVTTOOLS_EVENT_LOG_TYPE_SECURITY );

	result = evtinput_determine_event_log_type(
	          _SYSTEM_STRING( "application" ),
	          &event_log_type,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "event_log_type",
	 event_log_type,
	 EVTTOOLS_EVENT_LOG_TYPE_APPLICATION );

	/* Test unsupported values
	 */
	result = evtinput_determine_event_log_type(
	          _SYSTEM_STRING( "unknown" ),
	          &event_log_type,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = evtinput_determine_event_log_type(
	          _SYSTEM_STRING( "" ),
	          &event_log_type,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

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

/* Tests the evtinput_determine_event_log_type_from_filename function
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_evtinput_determine_event_log_type_from_filename(
      void )
{
	libcerror_error_t *error  = NULL;
	int event_log_type        = 0;
	int result                = 0;

	/* Test error cases
	 */
	result = evtinput_determine_event_log_type_from_filename(
	          NULL,
	          &event_log_type,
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

	result = evtinput_determine_event_log_type_from_filename(
	          _SYSTEM_STRING( "SysEvent.Evt" ),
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
	result = evtinput_determine_event_log_type_from_filename(
	          _SYSTEM_STRING( "SysEvent.Evt" ),
	          &event_log_type,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "event_log_type",
	 event_log_type,
	 EVTTOOLS_EVENT_LOG_TYPE_SYSTEM );

	result = evtinput_determine_event_log_type_from_filename(
	          _SYSTEM_STRING( "AppEvent.Evt" ),
	          &event_log_type,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "event_log_type",
	 event_log_type,
	 EVTTOOLS_EVENT_LOG_TYPE_APPLICATION );

	result = evtinput_determine_event_log_type_from_filename(
	          _SYSTEM_STRING( "SecEvent.Evt" ),
	          &event_log_type,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "event_log_type",
	 event_log_type,
	 EVTTOOLS_EVENT_LOG_TYPE_SECURITY );

	result = evtinput_determine_event_log_type_from_filename(
	          _SYSTEM_STRING( "Internet.Evt" ),
	          &event_log_type,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "event_log_type",
	 event_log_type,
	 EVTTOOLS_EVENT_LOG_TYPE_INTERNET_EXPLORER );

	result = evtinput_determine_event_log_type_from_filename(
	          _SYSTEM_STRING( "sysevent.evt" ),
	          &event_log_type,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "event_log_type",
	 event_log_type,
	 EVTTOOLS_EVENT_LOG_TYPE_SYSTEM );

	/* Test unsupported values
	 */
	result = evtinput_determine_event_log_type_from_filename(
	          _SYSTEM_STRING( "foo.evt" ),
	          &event_log_type,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = evtinput_determine_event_log_type_from_filename(
	          _SYSTEM_STRING( "" ),
	          &event_log_type,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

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
	 "evtinput_determine_event_log_type",
	 evt_test_tools_evtinput_determine_event_log_type );

	EVT_TEST_RUN(
	 "evtinput_determine_event_log_type_from_filename",
	 evt_test_tools_evtinput_determine_event_log_type_from_filename );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
