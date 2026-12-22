uiNamespace setVariable ["CHLV95_field", {
    private ["_display","_on","_text","_button","_right","_width","_scale","_state","_slot","_id","_i","_field","_orig","_new","_layout","_changed","_k","_pos","_ctrl","_active"];
    _display = _this select 0;
    _on = _this select 1;
    _text = _this select 2;
    _button = _display displayCtrl 302;
    if (isNull _button) exitWith {-1};
    _state = uiNamespace getVariable ["CHLV95_fieldState",[]];
    if ((count _state) > 0) then {
        if (isNull (_state select 0)) then { _state = [] };
    };
    _right = (ctrlPosition _button) select 0;
    _width = ((_right * 0.25) min (((ctrlPosition _button) select 3) * 18));
    _id = -1;
    if ((count _state) > 0) then { _id = _state select 1 };
    _active = [];
    for "_i" from 310 to 329 do {
        _field = _display displayCtrl _i;
        if (!(isNull _field)) then {
            if ((ctrlShown _field) && (_i != _id)) then { _active set [count _active,_i] };
        };
    };
    if ((count _state) > 0) then {
        _changed = !_on || (_right != (_state select 2)) || ((str _active) != (str (_state select 3)));
        _layout = _state select 4;
        {
            if ((str (ctrlPosition (_x select 0))) != (str (_x select 2))) then { _changed = true };
        } forEach _layout;
        if (_changed) then {
            {
                _ctrl = _x select 0;
                if ((str (ctrlPosition _ctrl)) == (str (_x select 2))) then {
                    _ctrl ctrlSetPosition (_x select 1);
                    _ctrl ctrlCommit 0;
                };
            } forEach _layout;
            _slot = _state select 0;
            _slot ctrlShow false;
            _slot ctrlSetText (_state select 6);
            _slot ctrlSetPosition (_state select 5);
            _slot ctrlCommit 0;
            uiNamespace setVariable ["CHLV95_fieldState",nil];
            _state = [];
        };
    };
    if (!_on) exitWith {0};
    if ((_right <= 0) || (_width <= 0)) exitWith {-1};
    if ((count _state) == 0) then {
        _id = -1;
        for "_i" from 310 to 329 do {
            _field = _display displayCtrl _i;
            if (!(isNull _field)) then {
                if (!(ctrlShown _field) && ((ctrlType _field) == 2)) then { _id = _i };
            };
        };
        if (_id >= 0) then {
            _slot = _display displayCtrl _id;
            _layout = [];
            _scale = (_right - _width) / _right;
            {
                _i = _x;
                for "_k" from 0 to 2 do {
                    _ctrl = _display displayCtrl (_i + 20 * _k);
                    if (!(isNull _ctrl)) then {
                        if (ctrlShown _ctrl) then {
                            _orig = ctrlPosition _ctrl;
                            _new = [(_orig select 0)*_scale,_orig select 1,(_orig select 2)*_scale,_orig select 3];
                            _ctrl ctrlSetPosition _new;
                            _ctrl ctrlCommit 0;
                            _layout set [count _layout,[_ctrl,_orig,ctrlPosition _ctrl]];
                        };
                    };
                };
            } forEach _active;
            _state = [_slot,_id,_right,_active,_layout,ctrlPosition _slot,ctrlText _slot];
            uiNamespace setVariable ["CHLV95_fieldState",_state];
        };
    };
    if (_id < 0) exitWith {-1};
    _slot = _state select 0;
    _pos = [_right - _width,0,_width,(ctrlPosition _button) select 3];
    if ((str (ctrlPosition _slot)) != (str _pos)) then {
        _slot ctrlSetPosition _pos;
        _slot ctrlCommit 0;
    };
    if (!(ctrlShown _slot)) then { _slot ctrlShow true };
    if ((ctrlText _slot) != _text) then { _slot ctrlSetText _text };
    if ((ctrlShown _slot) && ((ctrlText _slot) == _text)) exitWith {_id};
    -1
}];

uiNamespace setVariable ["CHLV95_update", {
    private ["_display","_stop","_text","_row","_id","_on","_bar"];
    _stop = _this select 0;
    _text = _this select 1;
    if (isNil "fn_vbs_editor_getDisplay") exitWith {[0,0,0]};
    _display = call fn_vbs_editor_getDisplay;
    if (isNull _display) exitWith {[0,0,0]};
    _bar = _display displayCtrl 300;
    if (isNull _bar) exitWith {[0,0,0]};
    _on = !_stop && (uiNamespace getVariable ["CHLV95_on",false]);
    _row = [_display,_stop,_on] call (uiNamespace getVariable "CHLV95_menu");
    _id = [_display,_on,_text] call (uiNamespace getVariable "CHLV95_field");
    if (_stop || !(ctrlShown _bar)) exitWith {[0,_row,_id]};
    if ((_id < 0) || (_row == -1) || (_row == -3)) exitWith {[0,_row,_id]};
    if (_on) exitWith {[2,_row,_id]};
    [1,_row,_id]
}];
