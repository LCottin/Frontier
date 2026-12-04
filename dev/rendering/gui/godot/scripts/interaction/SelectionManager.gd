extends RefCounted

signal selection_changed(survivor_id: int)   # -1 = nothing selected

const NO_SELECTION   := -1
var selected_id: int  = NO_SELECTION

func select(id: int) -> void:
	if id == selected_id:
		return
	selected_id = id
	selection_changed.emit(selected_id)

func clear() -> void:
	select(NO_SELECTION)
