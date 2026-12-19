// simplewall
// Copyright (c) 2016-2026 Henry++

#include "global.h"

VOID _app_getapptooltipstring (
	_Inout_ PR_STRINGBUILDER buffer,
	_In_ ULONG app_hash,
	_In_opt_ PITEM_NETWORK ptr_network,
	_In_opt_ PITEM_LOG ptr_log
)
{
	PITEM_APP_INFO ptr_app_info;
	R_STRINGBUILDER sb;
	PR_STRING path = NULL;
	PITEM_APP ptr_app;
	PR_STRING string, value;
	LONG traffic_error;

	ptr_app = _app_getappitem (app_hash);

	// file path
	if (ptr_app)
	{
		if (ptr_app->real_path)
		{
			path = ptr_app->real_path;
		}
		else if (ptr_app->display_name)
		{
			path = ptr_app->display_name;
		}
		else
		{
			path = ptr_app->original_path;
		}
	}
	else if (ptr_network)
	{
		path = ptr_network->path;
	}
	else if (ptr_log)
	{
		if (ptr_log->path)
			path = ptr_log->path;
	}

	if (ptr_log)
		_r_obj_appendstringbuilderformat (buffer, L"#%d - ", _InterlockedCompareExchange (&ptr_log->log_id, 0, 0));

	if (path)
	{
		_r_obj_appendstringbuilder2 (buffer, &path->sr);
		_r_obj_appendstringbuilder (buffer, SZ_CRLF);
	}

	// UDP accounting status
	if (ptr_network && ptr_network->protocol == IPPROTO_UDP && (ptr_network->is_stats_initialized || _InterlockedCompareExchange (&ptr_network->traffic_error, 0, 0)))
	{
		traffic_error = _InterlockedCompareExchange (&ptr_network->traffic_error, 0, 0);

		_r_obj_appendstringbuilder (buffer, _r_locale_getstring (traffic_error == ERROR_NOT_READY ? IDS_UDP_PENDING : (traffic_error ? IDS_UDP_UNAVAILABLE : IDS_UDP_ACCOUNTING)));

		if (traffic_error && traffic_error != ERROR_NOT_READY)
			_r_obj_appendstringbuilderformat (buffer, L" (%lu)", (ULONG)traffic_error);

		_r_obj_appendstringbuilder (buffer, SZ_CRLF);
	}

	// file information
	_r_obj_initializestringbuilder (&sb, 0);

	// file display name
	if (ptr_app)
	{
		if (ptr_app->display_name)
		{
			_r_obj_appendstringbuilder (&sb, SZ_TAB);
			_r_obj_appendstringbuilder2 (&sb, &ptr_app->display_name->sr);
			_r_obj_appendstringbuilder (&sb, SZ_CRLF);
		}
	}

	// file version
	ptr_app_info = _app_getappinfobyhash2 (app_hash);

	if (ptr_app_info)
	{
		if (!_r_obj_isstringempty (ptr_app_info->version_info))
		{
			_r_obj_appendstringbuilder (&sb, SZ_TAB);
			_r_obj_appendstringbuilder2 (&sb, &ptr_app_info->version_info->sr);
			_r_obj_appendstringbuilder (&sb, SZ_CRLF);
		}
	}

	// compile
	if (!_r_obj_isstringempty2 (sb.string))
	{
		string = _r_obj_concatstrings (
			2,
			_r_locale_getstring (IDS_FILE),
			L":\r\n"
		);

		_r_obj_insertstringbuilder2 (&sb, 0, &string->sr);
		_r_obj_appendstringbuilder2 (buffer, &sb.string->sr);

		_r_obj_dereference (string);
	}

	// comment
	if (ptr_app)
	{
		if (!_r_obj_isstringempty (ptr_app->comment))
		{
			string = _r_obj_concatstrings (
				2,
				_r_locale_getstring (IDS_COMMENT),
				L":\r\n"
			);

			_r_obj_appendstringbuilder2 (buffer, &string->sr);

			_r_obj_appendstringbuilder (buffer, SZ_TAB);
			_r_obj_appendstringbuilder2 (buffer, &ptr_app->comment->sr);
			_r_obj_appendstringbuilder (buffer, SZ_CRLF);

			_r_obj_dereference (string);
		}
	}

	// file signature
	if (ptr_app_info)
	{
		if (!_r_obj_isstringempty (ptr_app_info->signature_info))
		{
			string = _r_obj_concatstrings (
				4,
				_r_locale_getstring (IDS_SIGNATURE),
				L":\r\n" SZ_TAB,
				ptr_app_info->signature_info->buffer,
				SZ_CRLF
			);

			_r_obj_appendstringbuilder2 (buffer, &string->sr);

			_r_obj_dereference (string);
		}
	}

	_r_obj_deletestringbuilder (&sb);

	// app timer
	if (ptr_app)
	{
		if (_app_istimerset (ptr_app))
		{
			value = _r_format_interval (ptr_app->timer - _r_unixtime_now ());

			if (value)
			{
				string = _r_obj_concatstrings (
					4,
					_r_locale_getstring (IDS_TIMELEFT),
					L":" SZ_TAB_CRLF,
					value->buffer,
					SZ_CRLF
				);

				_r_obj_appendstringbuilder2 (buffer, &string->sr);

				_r_obj_dereference (string);
				_r_obj_dereference (value);
			}
		}
	}

	// app rules
	value = _app_appexpandrules (app_hash, SZ_TAB_CRLF);

	if (value)
	{
		string = _r_obj_concatstrings (
			4,
			_r_locale_getstring (IDS_RULE),
			L":" SZ_TAB_CRLF,
			value->buffer,
			SZ_CRLF
		);

		_r_obj_appendstringbuilder2 (buffer, &string->sr);

		_r_obj_dereference (string);
		_r_obj_dereference (value);
	}

	// app notes
	if (ptr_app)
	{
		_r_obj_initializestringbuilder (&sb, 0);

		// app type
		if (ptr_app->type == DATA_APP_NETWORK)
		{
			_r_obj_appendstringbuilder (&sb, SZ_TAB);
			_r_obj_appendstringbuilder (&sb, _r_locale_getstring (IDS_HIGHLIGHT_NETWORK));
			_r_obj_appendstringbuilder (&sb, SZ_CRLF);
		}
		else if (ptr_app->type == DATA_APP_PICO)
		{
			_r_obj_appendstringbuilder (&sb, SZ_TAB);
			_r_obj_appendstringbuilder (&sb, _r_locale_getstring (IDS_HIGHLIGHT_PICO));
			_r_obj_appendstringbuilder (&sb, SZ_CRLF);
		}

		// app settings
		if (_app_isappfromsystem (ptr_app->real_path, app_hash))
		{
			_r_obj_appendstringbuilder (&sb, SZ_TAB);
			_r_obj_appendstringbuilder (&sb, _r_locale_getstring (IDS_HIGHLIGHT_SYSTEM));
			_r_obj_appendstringbuilder (&sb, SZ_CRLF);
		}

		if (_app_network_isapphaveconnection (app_hash))
		{
			_r_obj_appendstringbuilder (&sb, SZ_TAB);
			_r_obj_appendstringbuilder (&sb, _r_locale_getstring (IDS_HIGHLIGHT_CONNECTION));
			_r_obj_appendstringbuilder (&sb, SZ_CRLF);
		}

		if (ptr_app->is_silent)
		{
			_r_obj_appendstringbuilder (&sb, SZ_TAB);
			_r_obj_appendstringbuilder (&sb, _r_locale_getstring (IDS_HIGHLIGHT_SILENT));
			_r_obj_appendstringbuilder (&sb, SZ_CRLF);
		}

		if (ptr_app->is_undeletable)
		{
			_r_obj_appendstringbuilder (&sb, SZ_TAB);
			_r_obj_appendstringbuilder (&sb, _r_locale_getstring (IDS_DISABLEREMOVAL));
			_r_obj_appendstringbuilder (&sb, SZ_CRLF);
		}

		if (!_app_isappexists (ptr_app))
		{
			_r_obj_appendstringbuilder (&sb, SZ_TAB);
			_r_obj_appendstringbuilder (&sb, _r_locale_getstring (IDS_HIGHLIGHT_INVALID));
			_r_obj_appendstringbuilder (&sb, SZ_CRLF);
		}

		string = _r_obj_finalstringbuilder (&sb);

		if (!_r_obj_isstringempty2 (string))
		{
			_r_obj_insertstringbuilderformat (&sb, 0, L"%s:\r\n", _r_locale_getstring (IDS_NOTES));

			_r_obj_appendstringbuilder2 (buffer, &sb.string->sr);
		}

		_r_obj_deletestringbuilder (&sb);

		_r_obj_dereference (ptr_app);
	}

	// show additional log information
	if (ptr_log)
	{
		_r_obj_appendstringbuilder (buffer, _r_locale_getstring (IDS_TITLE_ADVANCED));
		_r_obj_appendstringbuilder (buffer, L":\r\n");

		_r_obj_appendstringbuilder (buffer, SZ_TAB);

		_r_obj_appendstringbuilder (buffer, _r_locale_getstring (IDS_FILTER));
		_r_obj_appendstringbuilder (buffer, L": ");

		if (ptr_log->filter_name)
		{
			_r_obj_appendstringbuilder2 (buffer, &ptr_log->filter_name->sr);
		}
		else
		{
			_r_obj_appendstringbuilder (buffer, _r_locale_getstring (IDS_STATUS_EMPTY));
		}

		_r_obj_appendstringbuilder (buffer, SZ_CRLF SZ_TAB);

		_r_obj_appendstringbuilder (buffer, _r_locale_getstring (IDS_LAYER));
		_r_obj_appendstringbuilder (buffer, L": ");

		if (ptr_log->layer_name)
		{
			_r_obj_appendstringbuilder2 (buffer, &ptr_log->layer_name->sr);
		}
		else
		{
			_r_obj_appendstringbuilder (buffer, _r_locale_getstring (IDS_STATUS_EMPTY));
		}

		_r_obj_appendstringbuilder (buffer, SZ_CRLF);
	}
}

_Ret_maybenull_
PR_STRING _app_gettooltipbylparam (
	_In_ HWND hwnd,
	_In_ INT listview_id,
	_In_ LONG_PTR lparam
)
{
	PR_STRING string1, string2;
	PITEM_NETWORK ptr_network;
	R_STRINGBUILDER sb;
	PITEM_RULE ptr_rule;
	PITEM_LOG ptr_log;

	UNREFERENCED_PARAMETER (hwnd);

	_r_obj_initializestringbuilder (&sb, 0);

	switch (listview_id)
	{
		case IDC_APPS_PROFILE:
		case IDC_APPS_SERVICE:
		case IDC_APPS_UWP:
		case IDC_RULE_APPS_ID:
		{
			_app_getapptooltipstring (&sb, (ULONG)lparam, NULL, NULL);
			break;
		}

		case IDC_RULES_BLOCKLIST:
		case IDC_RULES_SYSTEM:
		case IDC_RULES_CUSTOM:
		case IDC_APP_RULES_ID:
		{
			ptr_rule = _app_getrulebyid (lparam);

			if (!ptr_rule)
				break;

			// rule address
			string1 = _app_rulesexpandrules (ptr_rule->rule_remote);
			string2 = _app_rulesexpandrules (ptr_rule->rule_local);

			_r_obj_appendstringbuilderformat (
				&sb,
				L"%s (#%" TEXT (PR_LONG_PTR) L")\r\n%s (%s):\r\n%s%s\r\n%s (%s):\r\n%s%s",
				_r_obj_getstringordefault (ptr_rule->name, _r_locale_getstring (IDS_STATUS_EMPTY)),
				lparam,
				_r_locale_getstring (IDS_RULE),
				_r_locale_getstring (IDS_DIRECTION_REMOTE),
				SZ_TAB,
				_r_obj_getstringordefault (string1, _r_locale_getstring (IDS_STATUS_EMPTY)),
				_r_locale_getstring (IDS_RULE),
				_r_locale_getstring (IDS_DIRECTION_LOCAL),
				SZ_TAB,
				_r_obj_getstringordefault (string2, _r_locale_getstring (IDS_STATUS_EMPTY))
			);

			if (string1)
				_r_obj_dereference (string1);

			if (string2)
				_r_obj_dereference (string2);

			// rule apps
			if (ptr_rule->is_fordriver || ptr_rule->is_forservice || !_r_obj_isempty (ptr_rule->apps))
			{
				string1 = _app_rulesexpandapps (ptr_rule, TRUE, SZ_TAB_CRLF);

				if (string1)
				{
					string2 = _r_obj_concatstrings (
						4,
						SZ_CRLF,
						_r_locale_getstring (IDS_TAB_APPS),
						L":\r\n" SZ_TAB,
						string1->buffer
					);

					_r_obj_appendstringbuilder2 (&sb, &string2->sr);
					_r_obj_appendstringbuilder (&sb, SZ_CRLF);

					_r_obj_dereference (string1);
					_r_obj_dereference (string2);
				}
			}

			// comment
			if (!_r_obj_isstringempty (ptr_rule->comment))
			{
				string1 = _r_obj_concatstrings (
					3,
					SZ_CRLF,
					_r_locale_getstring (IDS_COMMENT),
					L":\r\n" SZ_TAB
				);

				_r_obj_appendstringbuilder2 (&sb, &string1->sr);
				_r_obj_appendstringbuilder2 (&sb, &ptr_rule->comment->sr);

				_r_obj_dereference (string1);
			}

			// rule notes
			if (ptr_rule->is_readonly && ptr_rule->type == DATA_RULE_USER)
			{
				string2 = _r_obj_concatstrings (
					4,
					SZ_CRLF,
					_r_locale_getstring (IDS_NOTES),
					L":\r\n" SZ_TAB,
					_r_locale_getstring (IDS_INTERNAL_RULE)
				);

				_r_obj_appendstringbuilder2 (&sb, &string2->sr);

				_r_obj_dereference (string2);
			}

			_r_obj_dereference (ptr_rule);

			break;
		}

		case IDC_NETWORK:
		{
			ptr_network = _app_network_getitem ((ULONG)lparam);

			if (!ptr_network)
				break;

			_app_getapptooltipstring (&sb, ptr_network->app_hash, ptr_network, NULL);

			_r_obj_dereference (ptr_network);

			break;
		}

		case IDC_LOG:
		{
			ptr_log = _app_getlogitem ((ULONG)lparam);

			if (!ptr_log)
				break;

			_app_getapptooltipstring (&sb, ptr_log->app_hash, NULL, ptr_log);

			_r_obj_dereference (ptr_log);

			break;
		}
	}

	string1 = _r_obj_finalstringbuilder (&sb);

	if (!_r_obj_isstringempty2 (string1))
		return string1;

	_r_obj_deletestringbuilder (&sb);

	return NULL;
}

BOOLEAN _app_settab_id (
	_In_ HWND hwnd,
	_In_ INT page_id
)
{
	PITEM_TAB_CONTEXT tab_context;
	HWND hctrl;

	if (!page_id)
		return FALSE;

	hctrl = GetDlgItem (hwnd, page_id);

	if (!hctrl)
		return FALSE;

	tab_context = _app_listview_getcontext (hwnd, INT_ERROR);

	if (!tab_context || (tab_context->listview_id == page_id && _r_wnd_isvisible (hctrl, FALSE)))
		return FALSE;

	for (INT i = 0; i < _r_tab_getitemcount (hwnd, IDC_TAB); i++)
	{
		tab_context = _app_listview_getcontext (hwnd, i);

		if (tab_context && tab_context->listview_id == page_id)
			return (_r_tab_selectitem (hwnd, IDC_TAB, i) != INT_ERROR);
	}

	if (page_id != IDC_APPS_PROFILE)
		return _app_settab_id (hwnd, IDC_APPS_PROFILE);

	return FALSE;
}

LPCWSTR _app_getstateaction (
	_In_ ENUM_INSTALL_TYPE install_type
)
{
	switch (install_type)
	{
		case INSTALL_DISABLED:
		{
			return _r_locale_getstring (IDS_TRAY_START);
		}

		case INSTALL_ENABLED:
		case INSTALL_ENABLED_TEMPORARY:
		{
			return _r_locale_getstring (IDS_TRAY_STOP);
		}

		default:
		{
			return NULL; // never match!
		}
	}
}

HBITMAP _app_getstatebitmap (
	_In_ ENUM_INSTALL_TYPE install_type
)
{
	switch (install_type)
	{
		case INSTALL_DISABLED:
		{
			return config.hbmp_enable;
		}

		case INSTALL_ENABLED:
		case INSTALL_ENABLED_TEMPORARY:
		{
			return config.hbmp_disable;
		}

		default:
		{
			return NULL; // never match!
		}
	}
}

LONG _app_getstateicon (
	_In_ ENUM_INSTALL_TYPE install_type
)
{
	switch (install_type)
	{
		case INSTALL_DISABLED:
		{
			return IDI_INACTIVE;
		}

		case INSTALL_ENABLED:
		case INSTALL_ENABLED_TEMPORARY:
		{
			return IDI_ACTIVE;
		}

		default:
		{
			return IDI_INACTIVE; // never match!
		}
	}
}

LPCWSTR _app_getstatelocale (
	_In_ ENUM_INSTALL_TYPE install_type
)
{
	switch (install_type)
	{
		case INSTALL_DISABLED:
		{
			return _r_locale_getstring (IDS_STATUS_FILTERS_INACTIVE);
		}

		case INSTALL_ENABLED:
		{
			return _r_locale_getstring (IDS_STATUS_FILTERS_ACTIVE);
		}

		case INSTALL_ENABLED_TEMPORARY:
		{
			return _r_locale_getstring (IDS_STATUS_FILTERS_ACTIVE_TEMP);
		}

		default:
		{
			return NULL; // never match!
		}
	}
}

BOOLEAN _app_initinterfacestate (
	_In_opt_ HWND hwnd,
	_In_ BOOLEAN is_forced
)
{
	if (!hwnd)
		return FALSE;

	if (is_forced || _r_toolbar_isenabled (config.hrebar, IDC_TOOLBAR, IDM_TRAY_START))
	{
		_r_toolbar_enablebutton (config.hrebar, IDC_TOOLBAR, IDM_TRAY_START, FALSE);
		_r_toolbar_enablebutton (config.hrebar, IDC_TOOLBAR, IDM_REFRESH, FALSE);

		_r_status_settextformat (hwnd, IDC_STATUSBAR, 0, L"%s...", _r_locale_getstring (IDS_STATUS_FILTERS_PROCESSING));

		return TRUE;
	}

	return FALSE;
}

VOID _app_restoreinterfacestate (
	_In_opt_ HWND hwnd,
	_In_ BOOLEAN is_enabled
)
{
	if (!hwnd || !is_enabled)
		return;

	_r_toolbar_enablebutton (config.hrebar, IDC_TOOLBAR, IDM_TRAY_START, TRUE);
	_r_toolbar_enablebutton (config.hrebar, IDC_TOOLBAR, IDM_REFRESH, TRUE);

	_r_status_settext (hwnd, IDC_STATUSBAR, 0, _app_getstatelocale (_wfp_getinstalltype ()));
}

VOID _app_setinterfacestate (
	_In_ HWND hwnd,
	_In_ LONG dpi_value
)
{
	HICON hicon_large, hicon_small;
	LONG icon_id, icon_large, icon_small;
	ENUM_INSTALL_TYPE install_type;

	install_type = _wfp_getinstalltype ();

	icon_small = _r_dc_getsystemmetrics (SM_CXSMICON, dpi_value);
	icon_large = _r_dc_getsystemmetrics (SM_CXICON, dpi_value);

	icon_id = _app_getstateicon (install_type);

	hicon_small = _r_sys_loadsharedicon (_r_sys_getimagebase (), MAKEINTRESOURCE (icon_id), icon_small);
	hicon_large = _r_sys_loadsharedicon (_r_sys_getimagebase (), MAKEINTRESOURCE (icon_id), icon_large);

	_r_wnd_seticon (hwnd, hicon_small, hicon_large);

	//_r_status_seticon (hwnd, IDC_STATUSBAR, 0, hicon_small);

	if (!_wfp_isfiltersapplying ())
		_r_status_settext (hwnd, IDC_STATUSBAR, 0, _app_getstatelocale (install_type));

	_r_toolbar_setbutton (config.hrebar, IDC_TOOLBAR, IDM_TRAY_START, _app_getstateaction (install_type), BTNS_BUTTON | BTNS_AUTOSIZE | BTNS_SHOWTEXT, 0, (install_type != INSTALL_DISABLED) ? 1 : 0);

	_app_settrayicon (hwnd, install_type);
}

VOID _app_settrayicon (
	_In_ HWND hwnd,
	_In_ ENUM_INSTALL_TYPE install_type
)
{
	LONG icon_size;

	icon_size = _r_dc_getsystemmetrics (SM_CXSMICON, _r_dc_gettaskbardpi ());

	_r_tray_setinfo (hwnd, &GUID_TrayIcon, _r_sys_loadsharedicon (_r_sys_getimagebase (), MAKEINTRESOURCE (_app_getstateicon (install_type)), icon_size), _r_app_getname ());
}

VOID _app_imagelist_init (
	_In_opt_ HWND hwnd,
	_In_ LONG dpi_value
)
{
	ULONG toolbar_ids[] = {IDP_SHIELD_ENABLE, IDP_SHIELD_DISABLE, IDP_REFRESH, IDP_SETTINGS, IDP_NOTIFICATIONS, IDP_LOG, IDP_LOGOPEN, IDP_LOGCLEAR, IDP_ADD, IDP_DONATE, IDP_LOGUI};
	ULONG rules_ids[] = {IDP_ALLOW, IDP_BLOCK};
	HBITMAP hbitmap;
	LONG size_large, size_small, size_toolbar;
	NTSTATUS status;

	SAFE_DELETE_OBJECT (config.hbmp_enable);
	SAFE_DELETE_OBJECT (config.hbmp_disable);
	SAFE_DELETE_OBJECT (config.hbmp_allow);
	SAFE_DELETE_OBJECT (config.hbmp_block);

	size_small = _r_dc_getsystemmetrics (SM_CXSMICON, dpi_value);
	size_large = _r_dc_getsystemmetrics (SM_CXICON, dpi_value);

	size_toolbar = _r_calc_clamp (_r_dc_getdpi (_r_config_getlong (L"ToolbarSize", PR_SIZE_ITEMHEIGHT, NULL), dpi_value), size_small, size_large);

	_r_res_loadimage (&config.hbmp_enable, _r_sys_getimagebase (), L"PNG", MAKEINTRESOURCE (IDP_SHIELD_ENABLE), &GUID_ContainerFormatPng, size_small, size_small);
	_r_res_loadimage (&config.hbmp_disable, _r_sys_getimagebase (), L"PNG", MAKEINTRESOURCE (IDP_SHIELD_DISABLE), &GUID_ContainerFormatPng, size_small, size_small);

	_r_res_loadimage (&config.hbmp_allow, _r_sys_getimagebase (), L"PNG", MAKEINTRESOURCE (IDP_ALLOW), &GUID_ContainerFormatPng, size_small, size_small);
	_r_res_loadimage (&config.hbmp_block, _r_sys_getimagebase (), L"PNG", MAKEINTRESOURCE (IDP_BLOCK), &GUID_ContainerFormatPng, size_small, size_small);

	// toolbar imagelist
	if (config.himg_toolbar)
	{
		_r_imagelist_setsize (config.himg_toolbar, size_toolbar, size_toolbar);
	}
	else
	{
		_r_imagelist_create (&config.himg_toolbar, size_toolbar, size_toolbar, ILC_COLOR32 | ILC_HIGHQUALITYSCALE, RTL_NUMBER_OF (toolbar_ids), RTL_NUMBER_OF (toolbar_ids));
	}

	if (config.himg_toolbar)
	{
		_r_imagelist_setimagecount (config.himg_toolbar, RTL_NUMBER_OF (toolbar_ids) + 1);

		for (ULONG_PTR i = 0; i < RTL_NUMBER_OF (toolbar_ids); i++)
		{
			status = _r_res_loadimage (&hbitmap, _r_sys_getimagebase (), L"PNG", MAKEINTRESOURCE (toolbar_ids[i]), &GUID_ContainerFormatPng, size_toolbar, size_toolbar);

			if (NT_SUCCESS (status))
			{
				_r_imagelist_replace (config.himg_toolbar, hbitmap, NULL, (INT)i);

				DeleteObject (hbitmap);
			}
		}

		if (config.htoolbar)
			_r_toolbar_setimagelist (config.htoolbar, 0, config.himg_toolbar);
	}

	// rules imagelist (small)
	if (config.himg_rules_small)
	{
		_r_imagelist_setsize (config.himg_rules_small, size_small, size_small);
	}
	else
	{
		_r_imagelist_create (&config.himg_rules_small, size_small, size_small, ILC_COLOR32 | ILC_HIGHQUALITYSCALE, RTL_NUMBER_OF (rules_ids), RTL_NUMBER_OF (rules_ids));
	}

	if (config.himg_rules_small)
	{
		_r_imagelist_setimagecount (config.himg_rules_small, RTL_NUMBER_OF (rules_ids) + 1);

		for (ULONG_PTR i = 0; i < RTL_NUMBER_OF (rules_ids); i++)
		{
			status = _r_res_loadimage (&hbitmap, _r_sys_getimagebase (), L"PNG", MAKEINTRESOURCE (rules_ids[i]), &GUID_ContainerFormatPng, size_small, size_small);

			if (NT_SUCCESS (status))
			{
				_r_imagelist_replace (config.himg_rules_small, hbitmap, NULL, (INT)i);

				DeleteObject (hbitmap);
			}
		}
	}

	// rules imagelist (large)
	if (config.himg_rules_large)
	{
		_r_imagelist_setsize (config.himg_rules_large, size_large, size_large);
	}
	else
	{
		_r_imagelist_create (&config.himg_rules_large, size_large, size_large, ILC_COLOR32 | ILC_HIGHQUALITYSCALE, RTL_NUMBER_OF (rules_ids), RTL_NUMBER_OF (rules_ids));
	}

	if (config.himg_rules_large)
	{
		_r_imagelist_setimagecount (config.himg_rules_large, RTL_NUMBER_OF (rules_ids) + 1);

		for (ULONG_PTR i = 0; i < RTL_NUMBER_OF (rules_ids); i++)
		{
			status = _r_res_loadimage (&hbitmap, _r_sys_getimagebase (), L"PNG", MAKEINTRESOURCE (rules_ids[i]), &GUID_ContainerFormatPng, size_large, size_large);

			if (NT_SUCCESS (status))
			{
				_r_imagelist_replace (config.himg_rules_large, hbitmap, NULL, (INT)i);

				DeleteObject (hbitmap);
			}
		}
	}
}

HFONT _app_createfont (
	_Inout_ PLOGFONT logfont,
	_In_opt_ LONG size,
	_In_ BOOLEAN is_underline,
	_In_ LONG dpi_value
)
{
	if (size)
		logfont->lfHeight = _r_dc_fontsizetoheight (size, dpi_value);

	logfont->lfUnderline = is_underline;
	logfont->lfCharSet = DEFAULT_CHARSET;
	logfont->lfQuality = DEFAULT_QUALITY;

	return CreateFontIndirectW (logfont);
}

VOID _app_windowloadfont (
	_In_ LONG dpi_value
)
{
	NONCLIENTMETRICS ncm = {0};

	ncm.cbSize = sizeof (NONCLIENTMETRICS);

	if (!_r_dc_getsystemparametersinfo (SPI_GETNONCLIENTMETRICS, ncm.cbSize, &ncm, dpi_value))
		return;

	SAFE_DELETE_OBJECT (config.wnd_font);

	config.wnd_font = _app_createfont (&ncm.lfMessageFont, 0, FALSE, 0);

	_app_toolbar_setfont ();
}

VOID _app_toolbar_init (
	_In_ HWND hwnd,
	_In_ LONG dpi_value
)
{
	ULONG button_size;

	config.hrebar = GetDlgItem (hwnd, IDC_REBAR);

	_app_windowloadfont (dpi_value);

	config.htoolbar = CreateWindowExW (
		0,
		TOOLBARCLASSNAMEW,
		NULL,
		WS_CHILD | WS_VISIBLE | CCS_NOPARENTALIGN | CCS_NODIVIDER | TBSTYLE_FLAT | TBSTYLE_LIST | TBSTYLE_TRANSPARENT | TBSTYLE_TOOLTIPS | TBSTYLE_AUTOSIZE,
		CW_USEDEFAULT,
		CW_USEDEFAULT,
		CW_USEDEFAULT,
		CW_USEDEFAULT,
		config.hrebar,
		(HMENU)IDC_TOOLBAR,
		_r_sys_getimagebase (),
		NULL
	);

	if (config.htoolbar)
	{
		_r_toolbar_setstyle (config.hrebar, IDC_TOOLBAR, TBSTYLE_EX_DOUBLEBUFFER | TBSTYLE_EX_MIXEDBUTTONS | TBSTYLE_EX_HIDECLIPPEDBUTTONS);

		_r_ctrl_setfont (config.htoolbar, 0, config.wnd_font); // fix font
		_r_toolbar_setimagelist (config.htoolbar, 0, config.himg_toolbar);

		_r_toolbar_addbutton (config.hrebar, IDC_TOOLBAR, IDM_TRAY_START, BTNS_BUTTON | BTNS_AUTOSIZE, NULL, TBSTATE_ENABLED, I_IMAGENONE);
		_r_toolbar_addseparator (config.hrebar, IDC_TOOLBAR);
		_r_toolbar_addbutton (config.hrebar, IDC_TOOLBAR, IDM_OPENRULESEDITOR, BTNS_BUTTON | BTNS_AUTOSIZE, NULL, TBSTATE_ENABLED, 8);
		_r_toolbar_addseparator (config.hrebar, IDC_TOOLBAR);
		_r_toolbar_addbutton (config.hrebar, IDC_TOOLBAR, IDM_TRAY_ENABLENOTIFICATIONS_CHK, BTNS_BUTTON | BTNS_AUTOSIZE, NULL, TBSTATE_ENABLED, 4);
		_r_toolbar_addbutton (config.hrebar, IDC_TOOLBAR, IDM_TRAY_ENABLELOG_CHK, BTNS_BUTTON | BTNS_AUTOSIZE, NULL, TBSTATE_ENABLED, 5);
		_r_toolbar_addbutton (config.hrebar, IDC_TOOLBAR, IDM_TRAY_ENABLEUILOG_CHK, BTNS_BUTTON | BTNS_AUTOSIZE, NULL, TBSTATE_ENABLED, 10);
		_r_toolbar_addseparator (config.hrebar, IDC_TOOLBAR);
		_r_toolbar_addbutton (config.hrebar, IDC_TOOLBAR, IDM_REFRESH, BTNS_BUTTON | BTNS_AUTOSIZE, NULL, TBSTATE_ENABLED, 2);
		_r_toolbar_addbutton (config.hrebar, IDC_TOOLBAR, IDM_SETTINGS, BTNS_BUTTON | BTNS_AUTOSIZE, NULL, TBSTATE_ENABLED, 3);
		_r_toolbar_addseparator (config.hrebar, IDC_TOOLBAR);
		_r_toolbar_addbutton (config.hrebar, IDC_TOOLBAR, IDM_TRAY_LOGSHOW, BTNS_BUTTON | BTNS_AUTOSIZE, NULL, TBSTATE_ENABLED, 6);
		_r_toolbar_addbutton (config.hrebar, IDC_TOOLBAR, IDM_TRAY_LOGCLEAR, BTNS_BUTTON | BTNS_AUTOSIZE, NULL, TBSTATE_ENABLED, 7);
		_r_toolbar_addseparator (config.hrebar, IDC_TOOLBAR);
		_r_toolbar_addbutton (config.hrebar, IDC_TOOLBAR, IDM_DONATE, BTNS_BUTTON | BTNS_AUTOSIZE, NULL, TBSTATE_ENABLED, 9);

		_r_toolbar_resize (config.hrebar, IDC_TOOLBAR);

		// insert toolbar
		button_size = _r_toolbar_getbuttonsize (config.hrebar, IDC_TOOLBAR);

		_r_rebar_insertband (hwnd, IDC_REBAR, REBAR_TOOLBAR_ID, config.htoolbar, RBBS_VARIABLEHEIGHT | RBBS_NOGRIPPER | RBBS_USECHEVRON, LOWORD (button_size), HIWORD (button_size));
	}

	// insert searchbar
	config.hsearchbar = CreateWindowExW (
		WS_EX_CLIENTEDGE,
		WC_EDITW,
		NULL,
		WS_CHILD | WS_CLIPSIBLINGS | WS_CLIPCHILDREN | ES_LEFT | ES_AUTOHSCROLL,
		CW_USEDEFAULT,
		CW_USEDEFAULT,
		CW_USEDEFAULT,
		CW_USEDEFAULT,
		config.hrebar,
		(HMENU)IDC_SEARCH,
		_r_sys_getimagebase (),
		NULL
	);

	if (!config.hsearchbar)
		return;

	_r_ctrl_setfont (config.hsearchbar, 0, config.wnd_font); // fix font

	_app_search_create (config.hsearchbar);

	_app_search_setvisible (hwnd, config.hsearchbar, dpi_value);
}

VOID _app_toolbar_resize (
	_In_ HWND hwnd,
	_In_ LONG dpi_value
)
{
	REBARBANDINFOW rbi;
	SIZE ideal_size = {0};
	ULONG button_size;

	_app_toolbar_setfont ();

	// the toolbar only ever grows its button size, so reset it and re-add the buttons; autosize widths (text + padding) are only calculated when the buttons are added, using the current font.
	// the menu bar is text-only; clear the default bitmap size, which the toolbar height at the creation dpi (e.g. 144 -> 96 dpi).
	//_r_toolbar_setbitmapsize (config.htoolbar, 0, 0, 0);

	// rescale the item padding for the current DPI (no vertical padding; the button height is set from the font height below).
	_r_toolbar_setpadding (config.htoolbar, 0, _r_calc_multipledivide (20, _r_dc_getwindowdpi (config.htoolbar), USER_DEFAULT_SCREEN_DPI), 0);
	_r_toolbar_setbuttonsize (config.htoolbar, 0, 0, 0);

	for (ULONG i = 0; i < _r_rebar_getcount (config.hrebar, 0); i++)
	{
		RtlZeroMemory (&rbi, sizeof (REBARBANDINFOW));

		rbi.cbSize = sizeof (REBARBANDINFOW);
		rbi.fMask = RBBIM_CHILD | RBBIM_ID | RBBIM_CHILDSIZE | RBBIM_IDEALSIZE;

		if (!_r_rebar_getinfo (config.hrebar, 0, i, &rbi))
			continue;

		if (rbi.wID == REBAR_TOOLBAR_ID)
		{
			if (!_r_toolbar_getidealsize (config.htoolbar, 0, FALSE, &ideal_size))
				continue;

			button_size = _r_toolbar_getbuttonsize (config.hrebar, IDC_TOOLBAR);

			// update the band height so the row shrinks/grows with the new button size
			rbi.cxMinChild = LOWORD (button_size);
			rbi.cyMinChild = HIWORD (button_size);
			rbi.cxIdeal = (UINT)ideal_size.cx;

			rbi.cyChild = HIWORD (button_size);

			// variable height bands never shrink below their current height unless capped, so pin the maximum to the child height (e.g. 144 -> 96 DPI)
			rbi.cyMaxChild = HIWORD (button_size);
		}
		else if (rbi.wID == REBAR_SEARCH_ID)
		{
			rbi.cxIdeal = _r_config_getboolean (L"IsShowSearchBar", TRUE, NULL) ? (UINT)_r_dc_getdpi (180, dpi_value) : 0;
			rbi.cxMinChild = rbi.cxIdeal;
			rbi.cyMinChild = 20;
		}
		else
		{
			continue;
		}

		_r_rebar_setinfo (config.hrebar, 0, i, &rbi);
	}

	_r_toolbar_resize (config.htoolbar, 0);
}

VOID _app_toolbar_setfont ()
{
	if (config.htoolbar)
		_r_ctrl_setfont (config.htoolbar, 0, config.wnd_font); // fix font

	if (config.hsearchbar)
		_r_ctrl_setfont (config.hsearchbar, 0, config.wnd_font); // fix font
}

VOID _app_window_resize (
	_In_ HWND hwnd,
	_In_ LPCRECT rect,
	_In_ LONG dpi_value
)
{
	PITEM_TAB_CONTEXT new_context, tab_context;
	HDWP hdefer;
	ULONG rebar_height;

	_app_toolbar_resize (hwnd, dpi_value);

	//_r_wnd_sendmessage (config.hrebar, 0, WM_SIZE, 0, 0);
	_r_wnd_sendmessage (hwnd, IDC_STATUSBAR, WM_SIZE, 0, 0);

	tab_context = _app_listview_getcontext (hwnd, INT_ERROR);

	if (!tab_context)
		return;

	rebar_height = _r_rebar_getheight (hwnd, IDC_REBAR);

	hdefer = BeginDeferWindowPos (2);

	if (hdefer)
	{
		hdefer = DeferWindowPos (hdefer, config.hrebar, NULL, 0, 0, rect->right, rebar_height, SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOOWNERZORDER);

		hdefer = DeferWindowPos (
			hdefer,
			GetDlgItem (hwnd, IDC_TAB),
			NULL,
			0,
			rebar_height,
			rect->right,
			rect->bottom - rebar_height - _r_status_getheight (hwnd, IDC_STATUSBAR),
			SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOOWNERZORDER
		);

		EndDeferWindowPos (hdefer);
	}

	for (INT i = 0; i < _r_tab_getitemcount (hwnd, IDC_TAB); i++)
	{
		new_context = _app_listview_getcontext (hwnd, i);

		if (!new_context)
			continue;

		_r_tab_adjustchild (hwnd, IDC_TAB, GetDlgItem (hwnd, new_context->listview_id));

		if (new_context->listview_id == tab_context->listview_id)
			_app_listview_resize (hwnd, new_context->listview_id, FALSE);
	}

	_app_refreshstatus (hwnd);
}

VOID _app_refreshstatus (
	_In_ HWND hwnd
)
{
	ITEM_STATUS status = {0};
	PR_STRING string[STATUSBAR_PARTS_COUNT] = {0};
	LONG calculated_width = 0, parts[STATUSBAR_PARTS_COUNT] = {0}, size[STATUSBAR_PARTS_COUNT] = {0}, spacing;
	HWND hstatus;
	HDC hdc;
	LONG dpi_value;

	hstatus = GetDlgItem (hwnd, IDC_STATUSBAR);

	if (!hstatus)
		return;

	hdc = GetDC (hstatus);

	if (!hdc)
		return;

	_r_dc_fixfont (hdc, hwnd, IDC_STATUSBAR); // fix font

	_app_getcount (&status);

	dpi_value = _r_dc_getwindowdpi (hwnd);

	spacing = _r_dc_getdpi (16, dpi_value);

	for (ULONG_PTR i = 0; i < RTL_NUMBER_OF (parts); i++)
	{
		switch (i)
		{
			case 1:
			{
				string[i] = _r_format_string (L"%s: %" TEXT (PR_ULONG_PTR), _r_locale_getstring (IDS_STATUS_UNUSED_APPS), status.apps_unused_count);
				break;
			}

			case 2:
			{
				string[i] = _r_format_string (L"%s: %" TEXT (PR_ULONG_PTR), _r_locale_getstring (IDS_STATUS_TIMER_APPS), status.apps_timer_count);
				break;
			}
		}

		if (i)
		{
			if (string[i])
			{
				size[i] = _r_dc_getfontwidth (hdc, &string[i]->sr, NULL) + spacing;

				calculated_width += size[i];
			}
		}
	}

	parts[0] = _r_ctrl_getwidth (hwnd, IDC_STATUSBAR) - calculated_width - _r_dc_getsystemmetrics (SM_CXVSCROLL, dpi_value) - (_r_dc_getsystemmetrics (SM_CXBORDER, dpi_value) * 4);

	parts[1] = parts[0] + size[1];
	parts[2] = parts[1] + size[2];

	_r_status_setparts (hwnd, IDC_STATUSBAR, parts, RTL_NUMBER_OF (parts));

	for (ULONG_PTR i = 1; i < STATUSBAR_PARTS_COUNT; i++)
	{
		if (string[i])
		{
			_r_status_settext (hwnd, IDC_STATUSBAR, (LONG)i, string[i]->buffer);

			_r_obj_dereference (string[i]);
		}
	}

	ReleaseDC (hstatus, hdc);
}
