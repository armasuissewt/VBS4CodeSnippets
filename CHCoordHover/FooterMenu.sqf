uiNamespace setVariable ["CHLV95_select", {
    private ["_list","_index","_enabled"];
    _list = _this select 0;
    _index = _this select 1;
    if (_index < 0) exitWith {false};
    if ((_list lbData _index) != "CHCoordHover_LV95") exitWith {false};
    _enabled = !(uiNamespace getVariable ["CHLV95_on",false]);
    uiNamespace setVariable ["CHLV95_on",_enabled];
    uiNamespace setVariable ["CHLV95_reset",true];
    true
}];

uiNamespace setVariable ["CHLV95_menu", {
    private ["_display","_stop","_on","_group","_menu","_bg","_state","_row","_i","_handler","_g","_m","_b","_h","_w","_orig","_new","_set","_title"];
    _display = _this select 0;
    _stop = _this select 1;
    _on = _this select 2;
    _group = _display displayCtrl 305;
    _menu = _display displayCtrl 306;
    _bg = _display displayCtrl 307;
    if ((isNull _group) || (isNull _menu) || (isNull _bg)) exitWith {-1};
    if (((ctrlType _menu) != 5) || ((ctrlClassName _menu) != "SB_OptionMenu")) exitWith {-1};
    _state = uiNamespace getVariable ["CHLV95_menuState",[]];
    if ((count _state) > 0) then {
        if (isNull (_state select 0)) then { _state = [] };
    };
    if (!(ctrlShown _group) && !_stop) exitWith {-2};
    _set = {
        _group ctrlSetPosition (_this select 0);
        _menu ctrlSetPosition (_this select 1);
        _bg ctrlSetPosition (_this select 2);
        _group ctrlCommit 0;
        _menu ctrlCommit 0;
        _bg ctrlCommit 0;
    };
    _row = -1;
    for "_i" from 0 to ((lbSize _menu) - 1) do {
        if ((_menu lbData _i) == "CHCoordHover_LV95") then { _row = _i };
    };
    if (_stop) exitWith {
        if (_row >= 0) then { _menu lbDelete _row };
        if ((count _state) > 0) then {
            _menu ctrlRemoveEventHandler ["LBSelChanged",_state select 1];
            (_state select 2) call _set;
        };
        uiNamespace setVariable ["CHLV95_menuState",nil];
        -1
    };
    if (uiNamespace getVariable ["CHLV95_reset",false]) then {
        uiNamespace setVariable ["CHLV95_reset",false];
        if (_row >= 0) then { _menu lbDelete _row; _row = -1 };
    };
    if ((_row < 0) && !((lbSize _menu) in [8,9])) exitWith {-3};
    if ((count _state) == 0) then {
        _handler = _menu ctrlAddEventHandler ["LBSelChanged","_this call (uiNamespace getVariable 'CHLV95_select')"];
        _g = ctrlPosition _group;
        _m = ctrlPosition _menu;
        _b = ctrlPosition _bg;
        _orig = [_g,_m,_b];
        _h = (_g select 3) / ((lbSize _menu) + 1);
        _w = _h * 5;
        _new = [
            [(_g select 0)-_w,(_g select 1)-_h,(_g select 2)+_w,(_g select 3)+_h],
            [_m select 0,_m select 1,(_m select 2)+_w,(_m select 3)+_h],
            [_b select 0,_b select 1,(_b select 2)+_w,(_b select 3)+_h]
        ];
        _state = [_menu,_handler,_orig,_new];
        uiNamespace setVariable ["CHLV95_menuState",_state];
    };
    if (_row < 0) then {
        _title = if (_on) then {"[x] Swiss Coordinates (LV95)"} else {"[ ] Swiss Coordinates (LV95)"};
        _row = _menu lbAdd _title;
        if (_row >= 0) then {
            _menu lbSetData [_row,"CHCoordHover_LV95"];
            _menu lbSetColor [_row,[0.25,1,0.75,1]];
        };
    };
    _new = _state select 3;
    if ((str (ctrlPosition _group)) != (str (_new select 0))) then { _new call _set };
    _row
}];
