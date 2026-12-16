// simplewall
// Copyright (c) 2016-2026 Henry++

#pragma once

FORCEINLINE BOOLEAN _app_isdisabledremoval (
	_In_ ULONG app_hash
)
{
	if (app_hash == config.my_hash || app_hash == config.ntoskrnl_hash || app_hash == config.svchost_hash || app_hash == config.wusvc_hash)
		return TRUE;

	return FALSE;
}

_Success_ (return)
BOOLEAN _app_getappinfo (
	_In_ PITEM_APP ptr_app,
	_In_ ENUM_INFO_DATA info_data,
	_Out_writes_bytes_all_ (length) PVOID buffer,
	_In_ ULONG_PTR length
);

_Success_ (return)
BOOLEAN _app_getappinfobyhash (
	_In_ ULONG app_hash,
	_In_ ENUM_INFO_DATA info_data,
	_Out_writes_bytes_all_ (length) PVOID buffer,
	_In_ ULONG_PTR length
);

_Success_ (return)
BOOLEAN _app_setappinfo (
	_In_ PITEM_APP ptr_app,
	_In_ ENUM_INFO_DATA info_data,
	_In_opt_ PVOID value
);

_Success_ (return)
BOOLEAN _app_setappinfobyhash (
	_In_ ULONG app_hash,
	_In_ ENUM_INFO_DATA info_data,
	_In_opt_ PVOID value
);

_Success_ (return)
BOOLEAN _app_getruleinfo (
	_In_ PITEM_RULE ptr_rule,
	_In_ ENUM_INFO_DATA info_data,
	_Out_writes_bytes_all_ (length) PVOID buffer,
	_In_ ULONG_PTR length
);

_Success_ (return)
BOOLEAN _app_getruleinfobyid (
	_In_ ULONG_PTR index,
	_In_ ENUM_INFO_DATA info_data,
	_Out_writes_bytes_all_ (length) PVOID buffer,
	_In_ ULONG_PTR length
);

_Ret_maybenull_
PITEM_APP _app_addapplication (
	_In_opt_ HWND hwnd,
	_In_ ENUM_TYPE_DATA type,
	_In_ PR_STRING path,
	_In_opt_ PR_STRING display_name,
	_In_opt_ PR_STRING real_path
);

PITEM_RULE _app_addrule (
	_In_opt_ PR_STRING name,
	_In_opt_ PR_STRING rule_remote,
	_In_opt_ PR_STRING rule_local,
	_In_ FWP_DIRECTION direction,
	_In_ FWP_ACTION_TYPE action,
	_In_ UINT8 protocol,
	_In_ ADDRESS_FAMILY af
);

_Ret_maybenull_
PITEM_RULE_CONFIG _app_addruleconfigtable (
	_In_ PR_HASHTABLE hashtable,
	_In_ ULONG rule_hash,
	_In_ PR_STRING rule_name,
	_In_ BOOLEAN is_enabled
);

_Ret_maybenull_
PITEM_APP _app_getappitem (
	_In_ ULONG app_hash
);

_Ret_maybenull_
PITEM_RULE _app_getrulebyid (
	_In_ ULONG_PTR index
);

_Ret_maybenull_
PITEM_RULE _app_getrulebyhash (
	_In_ ULONG rule_hash
);

_Ret_maybenull_
PITEM_RULE_CONFIG _app_getruleconfigitem (
	_In_ ULONG rule_hash
);

_Ret_maybenull_
PITEM_LOG _app_getlogitem (
	_In_ ULONG log_hash
);

_Success_ (return != 0)
ULONG _app_getlogapp (
	_In_ ULONG index
);

_Success_ (return != 0)
COLORREF _app_getappcolor (
	_In_ INT listview_id,
	_In_ ULONG app_hash,
	_In_ BOOLEAN is_systemapp,
	_In_ BOOLEAN is_validconnection
);

VOID _app_deleteappitem (
	_In_ HWND hwnd,
	_In_ ENUM_TYPE_DATA type,
	_In_ ULONG_PTR id_code
);

VOID _app_freeapplication (
	_In_opt_ HWND hwnd,
	_In_ ULONG app_hash
);

BOOLEAN _app_isappfromsystem (
	_In_opt_ PR_STRING path,
	_In_ ULONG app_hash
);

BOOLEAN _app_isapphavedrive (
	_In_ INT letter
);

BOOLEAN _app_isapphaverule (
	_In_ ULONG app_hash,
	_In_ BOOLEAN is_countdisabled
);

BOOLEAN _app_isappexists (
	_In_ PITEM_APP ptr_app
);

BOOLEAN _app_isappfound (
	_In_ ULONG app_hash
);

BOOLEAN _app_isappunused (
	_In_ PITEM_APP ptr_app
);

BOOLEAN _app_isappused (
	_In_ PITEM_APP ptr_app
);

BOOLEAN _app_issystemhash (
	_In_ ULONG app_hash
);

VOID _app_getcount (
	_Out_ PITEM_STATUS status
);

_Success_ (return != 0)
COLORREF _app_getrulecolor (
	_In_ INT listview_id,
	_In_ ULONG_PTR rule_idx
);

VOID _app_setappiteminfo (
	_In_ HWND hwnd,
	_In_ INT listview_id,
	_In_ INT item_id,
	_In_ PITEM_APP ptr_app
);

VOID _app_setruleiteminfo (
	_In_ HWND hwnd,
	_In_ INT listview_id,
	_In_ INT item_id,
	_In_ PITEM_RULE ptr_rule,
	_In_ BOOLEAN include_apps
);

VOID _app_ruleenable (
	_Inout_ PITEM_RULE ptr_rule,
	_In_ BOOLEAN is_enable,
	_In_ BOOLEAN is_createconfig
);

VOID _app_ruleremoveapp (
	_In_opt_ HWND hwnd,
	_In_ ULONG_PTR item_id,
	_In_ PITEM_RULE ptr_rule,
	_In_ ULONG app_hash
);

BOOLEAN _app_ruleblocklistsetchange (
	_Inout_ PITEM_RULE ptr_rule,
	_In_ LONG new_state
);

BOOLEAN _app_ruleblocklistsetstate (
	_Inout_ PITEM_RULE ptr_rule,
	_In_ LONG spy_state,
	_In_ LONG update_state,
	_In_ LONG extra_state
);

VOID _app_ruleblocklistset (
	_In_opt_ HWND hwnd,
	_In_ LONG spy_state,
	_In_ LONG update_state,
	_In_ LONG extra_state,
	_In_ BOOLEAN is_instantapply
);

_Ret_maybenull_
PR_STRING _app_appexpandrules (
	_In_ ULONG app_hash,
	_In_ LPCWSTR delimeter
);

_Ret_maybenull_
PR_STRING _app_rulesexpandapps (
	_In_ PITEM_RULE ptr_rule,
	_In_ BOOLEAN is_fordisplay,
	_In_ LPCWSTR delimeter
);

_Ret_maybenull_
PR_STRING _app_rulesexpandrules (
	_In_opt_ PR_STRING rule
);

BOOLEAN _app_isrulesupportedbyos (
	_In_ PCR_STRINGREF os_version
);

VOID _app_profile_initialize ();

NTSTATUS _app_profile_load_fromresource (
	_Out_ PDB_INFORMATION db_info,
	_In_ LPCWSTR resource_name
);

VOID _app_profile_load_fallback ();

VOID _app_profile_load_internal (
	_In_opt_ HWND hwnd,
	_In_ PR_STRING path,
	_In_ LPCWSTR resource_name,
	_Out_ PLONG64 out_timestamp
);

NTSTATUS _app_profile_load (
	_In_opt_ HWND hwnd,
	_In_opt_ PR_STRING path_custom
);

NTSTATUS _app_profile_save (
	_In_opt_ HWND hwnd
);

// auto rules

VOID NTAPI _app_dereferenceautorule (
	_In_ PVOID entry
);

VOID _app_autorules_initialize ();

VOID _app_autorules_clear ();

BOOLEAN _app_autorules_isempty ();

BOOLEAN _app_autorules_havepublisherrules ();

_Ret_maybenull_
PITEM_AUTORULE _app_autorules_add (
	_In_opt_ PR_STRING publisher,
	_In_opt_ PR_STRING path_pattern,
	_In_ BOOLEAN is_allow
);

BOOLEAN _app_autorules_remove (
	_In_ ULONG_PTR index
);

_Ret_maybenull_
PR_STRING _app_autorules_getdescription (
	_In_ PITEM_AUTORULE ptr_rule
);

_Ret_maybenull_
PR_STRING _app_autorules_makepathpattern (
	_In_ PR_STRING path,
	_Out_opt_ PBOOLEAN is_random
);

_Ret_maybenull_
PR_STRING _app_autorules_getappsignature (
	_In_ PITEM_APP ptr_app,
	_In_ BOOLEAN is_allowsync
);

_Success_ (return)
BOOLEAN _app_autorules_match (
	_In_ PITEM_APP ptr_app,
	_In_opt_ PR_STRING signature,
	_Out_ PBOOLEAN is_allow
);

BOOLEAN _app_autorules_applytoapp (
	_In_opt_ HWND hwnd,
	_In_ PITEM_APP ptr_app,
	_In_ BOOLEAN is_allowsync
);

ULONG _app_autorules_countpending (
	_In_ PITEM_AUTORULE ptr_rule,
	_In_ ULONG exclude_hash
);

VOID _app_autorules_generatemenu (
	_In_ HMENU hmenu,
	_In_ ULONG app_hash,
	_In_ BOOLEAN is_allow
);

BOOLEAN _app_autorules_createfromnotify (
	_In_ HWND hwnd,
	_In_ INT ctrl_id
);

VOID _app_autorules_showmanager (
	_In_ HWND hwnd
);

VOID _app_autorules_removefrommenu (
	_In_ HWND hwnd,
	_In_ INT ctrl_id
);
