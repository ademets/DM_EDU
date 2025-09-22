// Copyright branedev, Inc. All Rights Reserved.
#pragma once

#include "dm_string.h"

struct dm_status {
	enum struct dm_status_code {
		okay,
		file_not_found,
		file_import_failed,
		invalid_nullpointer_arg,
		not_implemented,
		already_initialized,
		io_error,
		unkown
	}; // unset, success, ?
	dm_status_code state{ dm_status_code::okay };
	dm_string error{};

	dm_status() {};
	//dm_status(void* payload) 
	dm_status(dm_status_code status_code) : state(status_code) {};
	dm_status(dm_status_code status_code, dm_string error_string) :
		state(status_code), error(error_string) {};

	bool is_ok() { return (state == dm_status_code::okay) ? true : false; }

	//explicit operator bool() const { return dm_string_is_empty(error); }
	//bool is_fatal() { return !is_ok(); }
	//#ifdef DM_DEBUG_ERROR_INFO
	//dm_string filename;
	//dm_string func_name;
	//int line;
	//#endif
};
