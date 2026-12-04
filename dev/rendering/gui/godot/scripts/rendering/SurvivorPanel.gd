extends PanelContainer

const SelectionManager := preload("res://scripts/interaction/SelectionManager.gd")

# [label shown, key in the snapshot]
const STATS := [["Health", "health"], ["Food", "satiety"]]

var selection: SelectionManager

var _title: Label
var _pos:   Label
var _bars := {}   # snapshot key -> ProgressBar


func _init() -> void:
	visible             = false
	mouse_filter        = Control.MOUSE_FILTER_STOP   # swallow clicks on the panel
	custom_minimum_size = Vector2(260, 0)

	var column := VBoxContainer.new()
	add_child(column)

	var header := HBoxContainer.new()
	column.add_child(header)

	_title                       = Label.new()
	_title.size_flags_horizontal = Control.SIZE_EXPAND_FILL
	header.add_child(_title)

	var close  := Button.new()
	close.text  = "✕"
	close.pressed.connect(func(): selection.clear())
	header.add_child(close)

	_pos = Label.new()
	column.add_child(_pos)

	for stat in STATS:
		var lbl                  := Label.new()
		lbl.text                  = stat[0]
		lbl.custom_minimum_size.x = 70

		var row := HBoxContainer.new()
		row.add_child(lbl)
		column.add_child(row)

		var bar                   := ProgressBar.new()
		bar.size_flags_horizontal  = Control.SIZE_EXPAND_FILL
		bar.show_percentage        = false
		row.add_child(bar)

		_bars[stat[1]] = bar


func _ready() -> void:
	# Now in the tree: anchor bottom-left with an 18 px margin
	set_anchors_and_offsets_preset(Control.PRESET_BOTTOM_LEFT, Control.PRESET_MODE_MINSIZE, 18)


func set_selection(selection_manager: SelectionManager) -> void:
	selection = selection_manager
	selection.selection_changed.connect(_on_selection_changed)


func _unhandled_input(e: InputEvent) -> void:
	if visible and e.is_action_pressed("ui_cancel"):
		selection.clear()
		get_viewport().set_input_as_handled()


func _on_selection_changed(survivor_id: int) -> void:
	visible = survivor_id >= 0
	if visible:
		_title.text = "Survivor #%d" % survivor_id


# Called by Main every frame
func refresh(survivors: Array) -> void:
	if visible:
		var s := _find(survivors, selection.selected_id)
		if s.is_empty():
			selection.clear()   # died or vanished
			return
		var cell: Vector2 = s["position"]
		_pos.text = "Cell (%d, %d)" % [cell.x, cell.y]
		for key in _bars:
			_bars[key].value = s[key]


func _find(survivors: Array, id: int) -> Dictionary:
	for s in survivors:
		if s["id"] == id:
			return s
	return {}
