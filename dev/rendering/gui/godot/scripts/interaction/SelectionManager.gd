extends RefCounted

signal selection_changed(survivor_id: int)

const NO_SELECTION   := -1
var selected_id: int  = NO_SELECTION

func select(survivor_id: int) -> void:
	if survivor_id == selected_id:
		return
	selected_id = survivor_id
	selection_changed.emit(selected_id)


func clear() -> void:
	select(NO_SELECTION)
