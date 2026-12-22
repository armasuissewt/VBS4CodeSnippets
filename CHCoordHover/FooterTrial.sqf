private ["_display","_group","_menu","_bg","_name","_idx","_i","_rows","_action","_saved","_g","_m","_b","_h","_extra","_set","_key","_orig","_target"];
if (isNil "fn_vbs_editor_getDisplay") exitWith { "No editor function" };
_display = call fn_vbs_editor_getDisplay;
if (isNull _display) exitWith { "No editor display" };
_group = _display displayCtrl 305;
_menu = _display displayCtrl 306;
_bg = _display displayCtrl 307;
if ((isNull _group) || (isNull _menu) || (isNull _bg)) exitWith { "No footer" };
if (((ctrlType _menu) != 5) || ((ctrlClassName _menu) != "SB_OptionMenu")) exitWith { "Unexpected control" };
_name = "Swiss Coordinates (LV95)";
_action = "observe";
_idx = -1;
_key = "CHCoordHover_footerTrial26";
_saved = uiNamespace getVariable [_key,[]];

if ((count _saved) > 0) then {
    if (isNull (_saved select 0)) then { _saved = [] };
};
for "_i" from 0 to ((lbSize _menu) - 1) do {
    if ((_menu lbText _i) == _name) then { _idx = _i };
};
_set = {
    _group ctrlSetPosition (_this select 0);
    _menu ctrlSetPosition (_this select 1);
    _bg ctrlSetPosition (_this select 2);
    _group ctrlCommit 0;
    _menu ctrlCommit 0;
    _bg ctrlCommit 0;
};
if ((_phase == 1) && (ctrlShown _group)) then {
    if ((_idx < 0) && ((lbSize _menu) in [8,9])) then {
        _idx = _menu lbAdd _name;
        if (_idx >= 0) then {
            _action = "inserted";
            _menu lbSetColor [_idx,[0.25,1,0.75,1]];
            if ((count _saved) == 0) then {
                _g = ctrlPosition _group;
                _m = ctrlPosition _menu;
                _b = ctrlPosition _bg;
                _orig = [_g,_m,_b];
                _h = (_g select 3) / (_idx + 1);
                _extra = _h * 5;
                _target = [
                    [(_g select 0)-_extra,(_g select 1)-_h,(_g select 2)+_extra,(_g select 3)+_h],
                    [_m select 0,_m select 1,(_m select 2)+_extra,(_m select 3)+_h],
                    [_b select 0,_b select 1,(_b select 2)+_extra,(_b select 3)+_h]
                ];
                _saved = [_menu,_orig,_target];
                uiNamespace setVariable [_key,_saved];
            };
        };
    };
    if ((_idx >= 0) && ((count _saved) == 3)) then {
        _target = _saved select 2;
        if ((str (ctrlPosition _group)) != (str (_target select 0))) then { _target call _set };
    };
};
if ((_phase == 2) && ((count _saved) == 3)) then {
    if (_idx >= 0) then { _menu lbDelete _idx };
    (_saved select 1) call _set;
    uiNamespace setVariable [_key,nil];
    _action = "restored";
};
_rows = [];
for "_i" from 0 to ((lbSize _menu) - 1) do {
    _rows set [count _rows, _menu lbText _i];
};
[_action, ctrlShown _group, _idx, lbSize _menu, _rows, ctrlPosition _group, ctrlPosition _menu]
