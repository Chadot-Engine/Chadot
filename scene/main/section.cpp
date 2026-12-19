/**************************************************************************/
/*  section.cpp                                                           */
/**************************************************************************/
/*                         This file is part of:                          */
/*                             CHADOT ENGINE                              */
/*                    https://chadot-engine.github.io/                    */
/**************************************************************************/
/* Copyright (c) 2024-present MemarDesign LLC. (Hamid.Memar)              */
/*                                                                        */
/* Permission is hereby granted, free of charge, to any person obtaining  */
/* a copy of this software and associated documentation files (the        */
/* "Software"), to deal in the Software without restriction, including    */
/* without limitation the rights to use, copy, modify, merge, publish,    */
/* distribute, sublicense, and/or sell copies of the Software, and to     */
/* permit persons to whom the Software is furnished to do so, subject to  */
/* the following conditions:                                              */
/*                                                                        */
/* The above copyright notice and this permission notice shall be         */
/* included in all copies or substantial portions of the Software.        */
/*                                                                        */
/* THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,        */
/* EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF     */
/* MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. */
/* IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY   */
/* CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT,   */
/* TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE      */
/* SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.                 */
/**************************************************************************/

#include "section.h"
#include "core/config/engine.h"
#include "core/object/class_db.h"

// Bindings
void Section::_bind_methods() {
	ClassDB::bind_method(D_METHOD("set_color", "color"), &Section::set_color);
	ClassDB::bind_method(D_METHOD("get_color"), &Section::get_color);
	ADD_PROPERTY(PropertyInfo(Variant::COLOR, "color"), "set_color", "get_color");

	ClassDB::bind_method(D_METHOD("set_icon", "icon"), &Section::set_icon);
	ClassDB::bind_method(D_METHOD("get_icon"), &Section::get_icon);
	ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "icon", PROPERTY_HINT_RESOURCE_TYPE, "Texture2D"), "set_icon", "get_icon");

	ClassDB::bind_method(D_METHOD("set_gradient", "gradient"), &Section::set_gradient);
	ClassDB::bind_method(D_METHOD("get_gradient"), &Section::get_gradient);
	ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "gradient", PROPERTY_HINT_RESOURCE_TYPE, "Gradient"), "set_gradient", "get_gradient");

	ClassDB::bind_method(D_METHOD("set_bold_title", "bold"), &Section::set_bold_title);
	ClassDB::bind_method(D_METHOD("is_bold_title"), &Section::is_bold_title);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "bold_title"), "set_bold_title", "is_bold_title");

	ClassDB::bind_method(D_METHOD("set_description", "description"), &Section::set_description);
	ClassDB::bind_method(D_METHOD("get_description"), &Section::get_description);
	ADD_PROPERTY(PropertyInfo(Variant::STRING, "description"), "set_description", "get_description");
}

// Setters/Getters
void Section::set_color(const Color &p_color) {
	if (color == p_color) {
		return;
	}
	color = p_color;
	_update_state(this);
}
Color Section::get_color() const {
	return color;
}
void Section::set_icon(const Ref<Texture2D> &p_icon) {
	if (icon == p_icon) {
		return;
	}
	icon = p_icon;
	_update_state(this);
}
Ref<Texture2D> Section::get_icon() const {
	return icon;
}
void Section::set_gradient(const Ref<Gradient> &p_gradient) {
	if (gradient == p_gradient) {
		return;
	}
	gradient = p_gradient;
	_update_state(this);
}
Ref<Gradient> Section::get_gradient() const {
	return gradient;
}
void Section::set_bold_title(bool p_bold) {
	if (bold_title == p_bold) {
		return;
	}
	bold_title = p_bold;
	_update_state(this);
}
bool Section::is_bold_title() const {
	return bold_title;
}
void Section::set_description(const String &p_description) {
	if (description == p_description) {
		return;
	}
	description = p_description;
	_update_state(this);
}
String Section::get_description() const {
	return description;
}

// Only for Editor
void Section::_update_state(Node *p_node) {
#ifdef TOOLS_ENABLED
	if (Engine::get_singleton()->is_editor_hint()) {
		p_node->emit_signal(SNAME("editor_state_changed"));
		for (int i = 0; i < p_node->get_child_count(); i++) {
			_update_state(p_node->get_child(i));
		}
	}
#endif
}

