call {
    private ["_display","_rows","_id","_ctrl","_type","_items","_i"];
    if (isNil "fn_vbs_editor_getDisplay") exitWith { "Editor function unavailable" };
    _display = call fn_vbs_editor_getDisplay;
    if (isNull _display) exitWith { "Editor display unavailable" };
    _rows = [];
    for "_id" from 300 to 329 do {
        _ctrl = _display displayCtrl _id;
        if (!(isNull _ctrl)) then {
            _type = ctrlType _ctrl;
            _items = [];
            if ((_id == 306) && (_type in [4,5,14])) then {
                for "_i" from 0 to ((lbSize _ctrl) - 1) do {
                    _items set [count _items, _ctrl lbText _i];
                };
            };
            _rows set [count _rows, [_id, ctrlClassName _ctrl, _type, ctrlShown _ctrl, ctrlPosition _ctrl, _items]];
        };
    };
    _rows
}
