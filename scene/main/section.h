/**************************************************************************/
/*  section.h                                                             */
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

#pragma once

#include "scene/main/node.h"
#include "scene/resources/texture.h"
#include "scene/resources/gradient.h"

class Section : public Node {
	GDCLASS(Section, Node);

private:
	Color color = Color(1.0, 1.0, 1.0);
	Ref<Texture2D> icon;
	Ref<Gradient> gradient;
	bool bold_title = false;
	String description;

protected:
	static void _bind_methods();

public:
	// Setters/Getters
	void set_color(const Color &p_color);
	Color get_color() const;
	void set_icon(const Ref<Texture2D> &p_icon);
	Ref<Texture2D> get_icon() const;
	void set_gradient(const Ref<Gradient> &p_gradient);
	Ref<Gradient> get_gradient() const;
	void set_bold_title(bool p_bold);
	bool is_bold_title() const;
	void set_description(const String &p_description);
	String get_description() const;

private:
	static void _update_state(Node *p_node);
};
