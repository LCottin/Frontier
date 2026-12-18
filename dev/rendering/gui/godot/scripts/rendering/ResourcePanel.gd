extends CanvasLayer

const REFRESH_INTERVAL := 0.2
const NO_SURVIVOR       := -1
const ALL               := -1

const STATUS_TEXT := {
	"ok": "",
	"unknown_survivor": "Unknown survivor.",
	"nothing_available": "Nothing available.",
	"nothing_moved": "Nothing moved (no room?).",
}

var _controller: Object = null
var _survivor_id: int   = NO_SURVIVOR
var _elapsed           := 0.0
var _ground:    Array   = []
var _inventory: Array   = []

var _panel:          PanelContainer
var _title:          Label
var _quantity:       SpinBox
var _ground_list:    VBoxContainer
var _inventory_list: VBoxContainer
var _status:         Label


func _ready() -> void:
	_build_ui()
	_show_panel(false)


func setup(controller: Object) -> void:
	_controller = controller


## Pass -1 (or any negative id) when nothing is selected: the panel hides.
func set_survivor(survivor_id: int) -> void:
	_build_ui()  # safe even if called before _ready
	_survivor_id = survivor_id
	_status.text = ""
	_ground      = []
	_inventory   = []
	_show_panel(_survivor_id >= 0 and _controller != null)
	_refresh(true)


func _process(delta: float) -> void:
	if _survivor_id < 0 or _controller == null:
		return

	_elapsed += delta
	if _elapsed >= REFRESH_INTERVAL:
		_elapsed = 0.0
		_refresh(false)


func _refresh(force: bool) -> void:
	if _survivor_id < 0 or _controller == null:
		return

	var ground: Array    = _controller.getSurvivorTileResources(_survivor_id)
	var inventory: Array = _controller.getSurvivorInventory(_survivor_id)

	# Polling also shows changes made by someone else (autonomous survivors
	# later): only rebuild the rows when the data really changed.
	if (not force) and (ground == _ground) and (inventory == _inventory):
		return

	_ground     = ground
	_inventory  = inventory
	_title.text = "Survivor %d" % _survivor_id
	_fill(_ground_list, _ground, "Gather", _on_gather)
	_fill(_inventory_list, _inventory, "Drop", _on_drop)


func _fill(list: VBoxContainer, stacks: Array, action_text: String, action: Callable) -> void:
	for child in list.get_children():
		list.remove_child(child)
		child.queue_free()

	if stacks.is_empty():
		var empty      := Label.new()
		empty.text      = "(empty)"
		empty.modulate  = Color(1, 1, 1, 0.5)
		list.add_child(empty)
		return

	for stack: Dictionary in stacks:
		list.add_child(_make_row(stack, action_text, action))


func _make_row(stack: Dictionary, action_text: String, action: Callable) -> HBoxContainer:
	var row := HBoxContainer.new()

	var label                   := Label.new()
	label.text                   = "%s  x%d" % [stack["name"], stack["quantity"]]
	label.size_flags_horizontal  = Control.SIZE_EXPAND_FILL
	row.add_child(label)

	var one := Button.new()
	one.text = "%s %d" % [action_text, int(_quantity.value)]
	one.pressed.connect(func() -> void: action.call(stack["id"], int(_quantity.value)))
	row.add_child(one)

	var all := Button.new()
	all.text = "All"
	all.pressed.connect(func() -> void: action.call(stack["id"], ALL))
	row.add_child(all)

	return row


func _on_gather(resource_id: int, quantity: int) -> void:
	_report(_controller.gatherResource(_survivor_id, resource_id, quantity))


func _on_drop(resource_id: int, quantity: int) -> void:
	_report(_controller.dropResource(_survivor_id, resource_id, quantity))


func _report(result: Dictionary) -> void:
	_status.text = STATUS_TEXT.get(result["status"], str(result["status"]))
	_refresh(true)


func _show_panel(visible_panel: bool) -> void:
	if _panel != null:
		_panel.visible = visible_panel


func _build_ui() -> void:
	if _panel != null:
		return

	_panel = PanelContainer.new()
	add_child(_panel)

	var box                 := VBoxContainer.new()
	box.custom_minimum_size  = Vector2(260, 0)
	_panel.add_child(box)

	_title = Label.new()
	box.add_child(_title)

	var quantity_row                     := HBoxContainer.new()
	var quantity_label                   := Label.new()
	quantity_label.text                   = "Quantity"
	quantity_label.size_flags_horizontal  = Control.SIZE_EXPAND_FILL
	box.add_child(quantity_row)
	quantity_row.add_child(quantity_label)

	_quantity           = SpinBox.new()
	_quantity.min_value = 1
	_quantity.max_value = 99
	_quantity.value     = 1
	_quantity.value_changed.connect(func(_v: float) -> void: _refresh(true))
	quantity_row.add_child(_quantity)

	var ground_title  := Label.new()
	ground_title.text  = "On the ground"
	_ground_list       = VBoxContainer.new()
	box.add_child(ground_title)
	box.add_child(_ground_list)

	var inventory_title  := Label.new()
	inventory_title.text  = "Inventory"
	_inventory_list       = VBoxContainer.new()
	box.add_child(inventory_title)
	box.add_child(_inventory_list)

	_status          = Label.new()
	_status.modulate = Color(1, 0.8, 0.4)
	box.add_child(_status)

	# Bottom-right corner, 12 px margin.
	_panel.set_anchors_and_offsets_preset(Control.PRESET_BOTTOM_RIGHT, Control.PRESET_MODE_MINSIZE, 12)
	_panel.grow_vertical = Control.GROW_DIRECTION_BEGIN
