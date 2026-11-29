/**************************************************************************/
/*  register_types.cpp                                                    */
/**************************************************************************/
/* License : Projekt Jenova Public Proprietary License (PJPPL v1.0)       */
/**************************************************************************/
/*                         This file is part of:                          */
/*                             CHADOT ENGINE                              */
/*                    https://chadot-engine.github.io                     */
/**************************************************************************/
/* Copyright (c) 2024-present MemarDesign LLC. (Hamid.Memar)              */
/**************************************************************************/

#include "register_types.h"

#include "core/config/engine.h"
#include "core/input/input.h"
#include "core/object/class_db.h"
#include "scene/3d/node_3d.h"
#include "scene/3d/camera_3d.h"
#include "core/math/math_funcs.h"
#include "core/math/random_number_generator.h"

// Handicam3D Implementation
class Handicam3D : public Camera3D {
	GDCLASS(Handicam3D, Camera3D);

private:
	// Properties
	bool enabled = true;
	int random_seed = 0;

	float handheld_position_amount = 0.008f;
	float handheld_rotation_amount = 0.65f;
	float handheld_movement_rate = 0.35f;
	float handheld_response = 1.4f;
	float breathing_amount = 0.35f;
	float breathing_rate = 0.18f;

	float tremor_amount = 0.015f;

	float hiccup_chance = 4.0f;
	float hiccup_amount = 1.8f;
	float hiccup_duration = 0.7f;

	float zoom_chance = 3.0f;
	float zoom_amount = 1.2f;
	float zoom_duration = 0.6f;

	float max_position_offset = 0.04f;
	float max_rotation_offset = 3.0f;
	float max_zoom_offset = 3.0f;

	// Runtime
	Ref<RandomNumberGenerator> rng;

	Vector3 movement_target;
	Vector3 rotation_target;

	Vector3 movement_offset;
	Vector3 rotation_offset;

	Vector3 movement_velocity;
	Vector3 rotation_velocity;

	Vector3 tremor_offset;

	Vector3 hiccup_axis;
	float hiccup_timer = 0.0f;
	bool hiccup_active = false;

	float zoom_timer = 0.0f;
	float zoom_direction = 1.0f;
	bool zoom_active = false;

	float elapsed_time = 0.0f;
	float breathing_phase = 0.0f;

	Transform3D previous_offset;
	float previous_fov_offset = 0.0f;
	bool has_applied_offset = false;

	Node3D *zoom_to_target_node = nullptr;

	bool zoom_to_active = false;
	float zoom_to_response = 5.0f;
	float zoom_to_target_fov_offset = 0.0f;

	Vector3 zoom_to_rotation_offset;
	Vector3 zoom_to_rotation_velocity;

	float zoom_to_fov_offset = 0.0f;
	float zoom_to_fov_velocity = 0.0f;

	float previous_zoom_to_fov_offset = 0.0f;

protected:
	static void _bind_methods() {
		// Method Bindings
		ClassDB::bind_method(D_METHOD("zoom_to_node3d", "node", "zoom_factor", "duration"), &Handicam3D::zoom_to_node3d);

		// Property Bindings
		ClassDB::bind_method(D_METHOD("set_enabled", "enabled"), &Handicam3D::set_enabled);
		ClassDB::bind_method(D_METHOD("is_enabled"), &Handicam3D::is_enabled);
		ADD_PROPERTY(PropertyInfo(Variant::BOOL, "enabled"), "set_enabled", "is_enabled");

		ClassDB::bind_method(D_METHOD("set_random_seed", "seed"), &Handicam3D::set_random_seed);
		ClassDB::bind_method(D_METHOD("get_random_seed"), &Handicam3D::get_random_seed);
		ADD_PROPERTY(PropertyInfo(Variant::INT, "random_seed"), "set_random_seed", "get_random_seed");

		ADD_GROUP("Handheld Movement", "handheld_");

		ClassDB::bind_method(D_METHOD("set_handheld_position_amount", "amount"), &Handicam3D::set_handheld_position_amount);
		ClassDB::bind_method(D_METHOD("get_handheld_position_amount"), &Handicam3D::get_handheld_position_amount);
		ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "handheld_position_amount", PROPERTY_HINT_RANGE, "0,0.05,0.001,or_greater,suffix:m"), "set_handheld_position_amount", "get_handheld_position_amount");

		ClassDB::bind_method(D_METHOD("set_handheld_rotation_amount", "amount"), &Handicam3D::set_handheld_rotation_amount);
		ClassDB::bind_method(D_METHOD("get_handheld_rotation_amount"), &Handicam3D::get_handheld_rotation_amount);
		ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "handheld_rotation_amount", PROPERTY_HINT_RANGE, "0,5,0.01,suffix:deg"), "set_handheld_rotation_amount", "get_handheld_rotation_amount");

		ClassDB::bind_method(D_METHOD("set_handheld_movement_rate", "rate"), &Handicam3D::set_handheld_movement_rate);
		ClassDB::bind_method(D_METHOD("get_handheld_movement_rate"), &Handicam3D::get_handheld_movement_rate);
		ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "handheld_movement_rate", PROPERTY_HINT_RANGE, "0.01,2,0.01"), "set_handheld_movement_rate", "get_handheld_movement_rate");

		ClassDB::bind_method(D_METHOD("set_handheld_response", "response"), &Handicam3D::set_handheld_response);
		ClassDB::bind_method(D_METHOD("get_handheld_response"), &Handicam3D::get_handheld_response);
		ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "handheld_response", PROPERTY_HINT_RANGE, "0.1,4,0.1,suffix:Hz"), "set_handheld_response", "get_handheld_response");

		ADD_GROUP("Breathing", "breathing_");

		ClassDB::bind_method(D_METHOD("set_breathing_amount", "amount"), &Handicam3D::set_breathing_amount);
		ClassDB::bind_method(D_METHOD("get_breathing_amount"), &Handicam3D::get_breathing_amount);
		ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "breathing_amount", PROPERTY_HINT_RANGE, "0,2,0.01"), "set_breathing_amount", "get_breathing_amount");

		ClassDB::bind_method(D_METHOD("set_breathing_rate", "rate"), &Handicam3D::set_breathing_rate);
		ClassDB::bind_method(D_METHOD("get_breathing_rate"), &Handicam3D::get_breathing_rate);
		ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "breathing_rate", PROPERTY_HINT_RANGE, "0,1,0.01,suffix:Hz"), "set_breathing_rate", "get_breathing_rate");

		ADD_GROUP("Micro Tremor", "tremor_");

		ClassDB::bind_method(D_METHOD("set_tremor_amount", "amount"), &Handicam3D::set_tremor_amount);
		ClassDB::bind_method(D_METHOD("get_tremor_amount"), &Handicam3D::get_tremor_amount);
		ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "tremor_amount", PROPERTY_HINT_RANGE, "0,0.2,0.001,suffix:deg"), "set_tremor_amount", "get_tremor_amount");

		ADD_GROUP("Hiccups", "hiccup_");

		ClassDB::bind_method(D_METHOD("set_hiccup_chance", "chance"), &Handicam3D::set_hiccup_chance);
		ClassDB::bind_method(D_METHOD("get_hiccup_chance"), &Handicam3D::get_hiccup_chance);
		ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "hiccup_chance", PROPERTY_HINT_RANGE, "0,100,0.1,suffix:%"), "set_hiccup_chance", "get_hiccup_chance");

		ClassDB::bind_method(D_METHOD("set_hiccup_amount", "amount"), &Handicam3D::set_hiccup_amount);
		ClassDB::bind_method(D_METHOD("get_hiccup_amount"), &Handicam3D::get_hiccup_amount);
		ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "hiccup_amount", PROPERTY_HINT_RANGE, "0,10,0.1,suffix:deg"), "set_hiccup_amount", "get_hiccup_amount");

		ClassDB::bind_method(D_METHOD("set_hiccup_duration", "duration"), &Handicam3D::set_hiccup_duration);
		ClassDB::bind_method(D_METHOD("get_hiccup_duration"), &Handicam3D::get_hiccup_duration);
		ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "hiccup_duration", PROPERTY_HINT_RANGE, "0.01,3,0.01,suffix:s"), "set_hiccup_duration", "get_hiccup_duration");

		ADD_GROUP("Zoom Artifacts", "zoom_");

		ClassDB::bind_method(D_METHOD("set_zoom_chance", "chance"), &Handicam3D::set_zoom_chance);
		ClassDB::bind_method(D_METHOD("get_zoom_chance"), &Handicam3D::get_zoom_chance);
		ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "zoom_chance", PROPERTY_HINT_RANGE, "0,100,0.1,suffix:%"), "set_zoom_chance", "get_zoom_chance");

		ClassDB::bind_method(D_METHOD("set_zoom_amount", "amount"), &Handicam3D::set_zoom_amount);
		ClassDB::bind_method(D_METHOD("get_zoom_amount"), &Handicam3D::get_zoom_amount);
		ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "zoom_amount", PROPERTY_HINT_RANGE, "0,5,0.01,suffix:deg"), "set_zoom_amount", "get_zoom_amount");

		ClassDB::bind_method(D_METHOD("set_zoom_duration", "duration"), &Handicam3D::set_zoom_duration);
		ClassDB::bind_method(D_METHOD("get_zoom_duration"), &Handicam3D::get_zoom_duration);
		ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "zoom_duration", PROPERTY_HINT_RANGE, "0.01,3,0.01,suffix:s"), "set_zoom_duration", "get_zoom_duration");

		ADD_GROUP("Limits", "max_");

		ClassDB::bind_method(D_METHOD("set_max_position_offset", "amount"), &Handicam3D::set_max_position_offset);
		ClassDB::bind_method(D_METHOD("get_max_position_offset"), &Handicam3D::get_max_position_offset);
		ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "max_position_offset", PROPERTY_HINT_RANGE, "0,0.5,0.001,suffix:m"), "set_max_position_offset", "get_max_position_offset");

		ClassDB::bind_method(D_METHOD("set_max_rotation_offset", "amount"), &Handicam3D::set_max_rotation_offset);
		ClassDB::bind_method(D_METHOD("get_max_rotation_offset"), &Handicam3D::get_max_rotation_offset);
		ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "max_rotation_offset", PROPERTY_HINT_RANGE, "0,15,0.1,suffix:deg"), "set_max_rotation_offset", "get_max_rotation_offset");

		ClassDB::bind_method(D_METHOD("set_max_zoom_offset", "amount"), &Handicam3D::set_max_zoom_offset);
		ClassDB::bind_method(D_METHOD("get_max_zoom_offset"), &Handicam3D::get_max_zoom_offset);
		ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "max_zoom_offset", PROPERTY_HINT_RANGE, "0,10,0.1,suffix:deg"), "set_max_zoom_offset", "get_max_zoom_offset");
	}

private:
	// Internal Helpers
	inline float smoothstep(float p_value) {
		float t = CLAMP(p_value, 0.0f, 1.0f);
		return t * t * (3.0f - 2.0f * t);
	}
	inline float event_envelope(float p_time, float p_duration) {
		if (p_time <= 0.0f || p_time >= p_duration || p_duration <= 0.0f) {
			return 0.0f;
		}

		float attack = p_duration * 0.12f;
		float decay = p_duration * 0.30f;

		float peak_time = Math::log(1.0f + decay / attack) * attack * decay / (attack + decay);
		float peak_value = (1.0f - Math::exp(-peak_time / attack)) * Math::exp(-peak_time / decay);

		float value = (1.0f - Math::exp(-p_time / attack)) * Math::exp(-p_time / decay);

		return value / MAX(peak_value, 0.001f);
	}
	inline float random_chance(float p_percentage, float p_delta) {
		if (p_percentage <= 0.0f) {
			return false;
		}

		if (p_percentage >= 100.0f) {
			return true;
		}

		float probability = 1.0f - Math::pow(1.0f - p_percentage / 100.0f, p_delta / 60.0f);
		return rng->randf() < probability;
	}
	inline float brownian(float p_current, float p_rate, float p_amount, float p_delta) {
		float decay = Math::exp(-MAX(p_rate, 0.001f) * p_delta);
		float variance = p_amount * Math::sqrt(MAX(0.0f, 1.0f - decay * decay));
		return p_current * decay + rng->randfn(0.0f, variance);
	}
	inline Vector3 brownian_vector(Vector3 p_current, float p_rate, float p_amount, float p_delta) {
		return Vector3(brownian(p_current.x, p_rate, p_amount, p_delta), brownian(p_current.y, p_rate, p_amount, p_delta), brownian(p_current.z, p_rate, p_amount, p_delta));
	}
	inline Vector3 spring_vector(Vector3 p_current, Vector3 p_velocity, Vector3 p_target, float p_frequency, float p_delta, Vector3 &r_velocity) {
		float omega = MAX(p_frequency, 0.01f) * Math::TAU;

		Vector3 acceleration = (p_target - p_current) * (omega * omega) - p_velocity * (2.0f * omega);
		r_velocity += acceleration * p_delta;
		p_current += r_velocity * p_delta;
		return p_current;
	}
	inline Vector3 clamp_vector(Vector3 p_value, float p_limit) {
		return Vector3(CLAMP(p_value.x, -p_limit, p_limit), CLAMP(p_value.y, -p_limit, p_limit), CLAMP(p_value.z, -p_limit, p_limit));
	}

	// Internal Methods
	void restore_camera() {
		if (!has_applied_offset) {
			return;
		}

		set_transform(get_transform() * previous_offset.affine_inverse());
		set_fov(get_fov() - previous_fov_offset - previous_zoom_to_fov_offset);

		has_applied_offset = false;
	}
	void reset_simulation() {
		movement_target = Vector3();
		rotation_target = Vector3();

		movement_offset = Vector3();
		rotation_offset = Vector3();

		movement_velocity = Vector3();
		rotation_velocity = Vector3();

		tremor_offset = Vector3();

		hiccup_timer = 0.0f;
		hiccup_active = false;

		zoom_timer = 0.0f;
		zoom_active = false;

		elapsed_time = 0.0f;
		breathing_phase = 0.0f;
	}
	void start_hiccup() {
		hiccup_active = true;
		hiccup_timer = 0.0f;

		hiccup_axis = Vector3(rng->randf_range(-0.2f, 0.2f), rng->randf_range(0.85f, 1.0f), rng->randf_range(-0.15f, 0.15f)).normalized();

		if (rng->randf() < 0.5f) {
			hiccup_axis = -hiccup_axis;
		}
	}
	void start_zoom() {
		zoom_active = true;
		zoom_timer = 0.0f;
		zoom_direction = rng->randf() < 0.5f ? -1.0f : 1.0f;
	}

	// Main Simulator
	void simulate(float p_delta) {
		if (!enabled || p_delta <= 0.0f) {
			return;
		}

		float delta = MIN(p_delta, 0.05f);

		elapsed_time += delta;
		breathing_phase += breathing_rate * Math::TAU * delta;

		restore_camera();

		Transform3D base_transform = get_transform();
		Transform3D base_global_transform = get_global_transform();
		float base_fov = get_fov();

		// Natural Zoom to Target Spring
		if (zoom_to_active && zoom_to_target_node) {
			Vector3 direction = zoom_to_target_node->get_global_position() - base_global_transform.origin;

			if (direction.length_squared() > 0.0001f) {
				Basis desired_basis = Basis::looking_at(direction.normalized(), Vector3::UP);
				Quaternion current_rotation = base_global_transform.basis.get_rotation_quaternion();
				Quaternion desired_rotation = desired_basis.get_rotation_quaternion();

				Quaternion relative_rotation = current_rotation.inverse() * desired_rotation;
				Vector3 target_rotation = relative_rotation.get_euler();

				target_rotation.x = Math::wrapf((double)target_rotation.x, -Math::PI, Math::PI);
				target_rotation.y = Math::wrapf((double)target_rotation.y, -Math::PI, Math::PI);
				target_rotation.z = Math::wrapf((double)target_rotation.z, -Math::PI, Math::PI);

				float omega = zoom_to_response;
				float decay = Math::exp(-omega * delta);

				Vector3 displacement = zoom_to_rotation_offset - target_rotation;
				Vector3 spring_term = zoom_to_rotation_velocity + displacement * omega;

				zoom_to_rotation_offset = target_rotation + (displacement + spring_term * delta) * decay;
				zoom_to_rotation_velocity = (zoom_to_rotation_velocity - spring_term * (omega * delta)) * decay;
			}

			float omega = zoom_to_response;
			float decay = Math::exp(-omega * delta);

			float displacement = zoom_to_fov_offset - zoom_to_target_fov_offset;
			float spring_term = zoom_to_fov_velocity + displacement * omega;

			zoom_to_fov_offset = zoom_to_target_fov_offset + (displacement + spring_term * delta) * decay;
			zoom_to_fov_velocity = (zoom_to_fov_velocity - spring_term * (omega * delta)) * decay;

			if (zoom_to_rotation_velocity.length_squared() < 0.000001f && zoom_to_rotation_offset.distance_squared_to(zoom_to_target_node ? (zoom_to_target_node->get_global_position() - base_global_transform.origin).length_squared() > 0.0001f ? zoom_to_rotation_offset : zoom_to_rotation_offset : zoom_to_rotation_offset) < 0.000001f && Math::abs(zoom_to_fov_velocity) < 0.0001f) {
				zoom_to_active = false;
				zoom_to_target_node = nullptr;
			}
		}

		// Brownian Movement
		movement_target = brownian_vector(movement_target, handheld_movement_rate, handheld_position_amount, delta);
		rotation_target = brownian_vector(rotation_target, handheld_movement_rate, handheld_rotation_amount, delta);

		// Inertial Camera Movement
		movement_offset = spring_vector(movement_offset, movement_velocity, movement_target, handheld_response, delta, movement_velocity);
		rotation_offset = spring_vector(rotation_offset, rotation_velocity, rotation_target, handheld_response, delta, rotation_velocity);

		// Breathing and Nody Sway
		float breath = Math::sin(breathing_phase);
		float sway = Math::sin(breathing_phase * 0.47f + 0.8f);

		Vector3 breathing_position(sway * breathing_amount * 0.0008f, breath * breathing_amount * 0.0015f, 0.0f);
		Vector3 breathing_rotation(breath * breathing_amount * 0.12f, sway * breathing_amount * 0.07f, Math::sin(breathing_phase * 0.65f) * breathing_amount * 0.10f);

		// Micro Tremor
		tremor_offset = brownian_vector(tremor_offset, 12.0f, tremor_amount, delta);

		// Hiccups
		if (!hiccup_active && random_chance(hiccup_chance, delta)) {
			start_hiccup();
		}

		Vector3 hiccup_rotation;
		Vector3 hiccup_position;

		if (hiccup_active) {
			hiccup_timer += delta;

			float envelope = event_envelope(hiccup_timer, hiccup_duration);

			hiccup_rotation = hiccup_axis * hiccup_amount * envelope;
			hiccup_position = Vector3(0.0f, 0.0f, -envelope * hiccup_amount * 0.0008f);

			if (hiccup_timer >= hiccup_duration) {
				hiccup_active = false;
			}
		}

		// Zoom Ring Instability
		if (!zoom_active && random_chance(zoom_chance, delta)) {
			start_zoom();
		}

		float zoom_offset = 0.0f;

		if (zoom_active) {
			zoom_timer += delta;

			float envelope = event_envelope(zoom_timer, zoom_duration);
			float rebound = Math::sin(zoom_timer * 18.0f) * Math::exp(-zoom_timer * 12.0f) * 0.12f;

			zoom_offset = zoom_direction * zoom_amount * (envelope + rebound);

			if (zoom_timer >= zoom_duration) {
				zoom_active = false;
			}
		}

		// Combine & Solve Final Movement
		Vector3 final_position = movement_offset + breathing_position + hiccup_position;
		Vector3 final_rotation = rotation_offset + breathing_rotation + tremor_offset + hiccup_rotation;

		final_position = clamp_vector(final_position, max_position_offset);
		final_rotation = clamp_vector(final_rotation, max_rotation_offset);
		zoom_offset = CLAMP(zoom_offset, -max_zoom_offset, max_zoom_offset);

		// Apply Camera Transform
		Transform3D offset;
		offset.basis = Basis::from_euler(zoom_to_rotation_offset) * Basis::from_euler(Vector3(Math::deg_to_rad(final_rotation.x), Math::deg_to_rad(final_rotation.y), Math::deg_to_rad(final_rotation.z)));
		offset.origin = final_position;

		set_transform(base_transform * offset);
		set_fov(CLAMP(base_fov + zoom_to_fov_offset + zoom_offset, 1.0f, 179.0f));

		previous_offset = offset;
		previous_fov_offset = zoom_offset;
		previous_zoom_to_fov_offset = zoom_to_fov_offset;
		has_applied_offset = true;
	}

	// Constructor/Deconstructor
	Handicam3D() {
		rng.instantiate();
		rng->randomize();
	}
	~Handicam3D()
	{
		if (rng.is_valid()) {
			rng.unref();
		}
	}

	// Handle Routines
	void _notification(int32_t p_what) {
		if (Engine::get_singleton()->is_editor_hint()) {
			return;
		}

		switch (p_what) {
			case NOTIFICATION_READY: {
				set_process(true);
				reset_simulation();
			} break;

			case NOTIFICATION_PROCESS: {
				simulate(get_process_delta_time());
			} break;

			case NOTIFICATION_EXIT_TREE: {
				restore_camera();
				reset_simulation();
			} break;

			default:
				break;
		}
	}

public:
	// Setters/Getters
	void set_enabled(bool p_enabled) {
		if (enabled == p_enabled) {
			return;
		}

		restore_camera();
		enabled = p_enabled;

		if (!enabled) {
			reset_simulation();
		}
	}
	bool is_enabled() const {
		return enabled;
	}
	void set_random_seed(int p_seed) {
		random_seed = p_seed;

		if (rng.is_valid()) {
			if (p_seed == 0) {
				rng->randomize();
			} else {
				rng->set_seed(static_cast<uint64_t>(p_seed));
			}
		}
	}
	int get_random_seed() const {
		return random_seed;
	}
	void set_handheld_position_amount(float p_value) { handheld_position_amount = MAX(0.0f, p_value); }
	float get_handheld_position_amount() const { return handheld_position_amount; }
	void set_handheld_rotation_amount(float p_value) { handheld_rotation_amount = MAX(0.0f, p_value); }
	float get_handheld_rotation_amount() const { return handheld_rotation_amount; }
	void set_handheld_movement_rate(float p_value) { handheld_movement_rate = MAX(0.001f, p_value); }
	float get_handheld_movement_rate() const { return handheld_movement_rate; }
	void set_handheld_response(float p_value) { handheld_response = MAX(0.01f, p_value); }
	float get_handheld_response() const { return handheld_response; }
	void set_breathing_amount(float p_value) { breathing_amount = MAX(0.0f, p_value); }
	float get_breathing_amount() const { return breathing_amount; }
	void set_breathing_rate(float p_value) { breathing_rate = MAX(0.0f, p_value); }
	float get_breathing_rate() const { return breathing_rate; }
	void set_tremor_amount(float p_value) { tremor_amount = MAX(0.0f, p_value); }
	float get_tremor_amount() const { return tremor_amount; }
	void set_hiccup_chance(float p_value) { hiccup_chance = CLAMP(p_value, 0.0f, 100.0f); }
	float get_hiccup_chance() const { return hiccup_chance; }
	void set_hiccup_amount(float p_value) { hiccup_amount = MAX(0.0f, p_value); }
	float get_hiccup_amount() const { return hiccup_amount; }
	void set_hiccup_duration(float p_value) { hiccup_duration = MAX(0.01f, p_value); }
	float get_hiccup_duration() const { return hiccup_duration; }
	void set_zoom_chance(float p_value) { zoom_chance = CLAMP(p_value, 0.0f, 100.0f); }
	float get_zoom_chance() const { return zoom_chance; }
	void set_zoom_amount(float p_value) { zoom_amount = MAX(0.0f, p_value); }
	float get_zoom_amount() const { return zoom_amount; }
	void set_zoom_duration(float p_value) { zoom_duration = MAX(0.01f, p_value); }
	float get_zoom_duration() const { return zoom_duration; }
	void set_max_position_offset(float p_value) { max_position_offset = MAX(0.0f, p_value); }
	float get_max_position_offset() const { return max_position_offset; }
	void set_max_rotation_offset(float p_value) { max_rotation_offset = MAX(0.0f, p_value); }
	float get_max_rotation_offset() const { return max_rotation_offset; }
	void set_max_zoom_offset(float p_value) { max_zoom_offset = MAX(0.0f, p_value); }
	float get_max_zoom_offset() const { return max_zoom_offset; }

public:
	// Public Methods
	void zoom_to_node3d(Node3D *p_node, float p_multiplier, float p_duration) {
		if (!p_node || p_multiplier <= 0.0f || p_duration <= 0.0f) {
			return;
		}

		restore_camera();

		float current_fov = get_fov();

		zoom_to_target_node = p_node;
		zoom_to_target_fov_offset = current_fov / p_multiplier - current_fov;
		zoom_to_response = 4.6f / p_duration;
		zoom_to_active = true;
	}
};

// FreeCamera3D Implementation
class FreeCamera3D : public Camera3D {
	GDCLASS(FreeCamera3D, Camera3D);

private:
	// Properties
	float move_speed = 10.0f;
	float mouse_sensitivity = 0.1f;
	float fov_zoom_multiplier = 1.01f;
	float slow_multiplier = 0.2f;
	float fast_multiplier = 4.0f;

	// Runtime Variables
	float pitch = 0.0f;
	float yaw = 0.0f;
	bool mouse_captured = false;
	Input::MouseMode previous_mouse_mode = Input::MouseMode::MOUSE_MODE_VISIBLE;

protected:
	static void _bind_methods() {
		// Property Bindings
		ClassDB::bind_method(D_METHOD("set_move_speed", "speed"), &FreeCamera3D::set_move_speed);
		ClassDB::bind_method(D_METHOD("get_move_speed"), &FreeCamera3D::get_move_speed);
		ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "move_speed", PROPERTY_HINT_RANGE, "0.1,100,0.1"), "set_move_speed", "get_move_speed");

		ClassDB::bind_method(D_METHOD("set_mouse_sensitivity", "sensitivity"), &FreeCamera3D::set_mouse_sensitivity);
		ClassDB::bind_method(D_METHOD("get_mouse_sensitivity"), &FreeCamera3D::get_mouse_sensitivity);
		ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "mouse_sensitivity", PROPERTY_HINT_RANGE, "0.001,2,0.001"), "set_mouse_sensitivity", "get_mouse_sensitivity");

		ClassDB::bind_method(D_METHOD("set_fov_zoom_multiplier", "multiplier"), &FreeCamera3D::set_fov_zoom_multiplier);
		ClassDB::bind_method(D_METHOD("get_fov_zoom_multiplier"), &FreeCamera3D::get_fov_zoom_multiplier);
		ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "fov_zoom_multiplier", PROPERTY_HINT_RANGE, "1.001,1.1,0.001"), "set_fov_zoom_multiplier", "get_fov_zoom_multiplier");

		ClassDB::bind_method(D_METHOD("set_slow_multiplier", "multiplier"), &FreeCamera3D::set_slow_multiplier);
		ClassDB::bind_method(D_METHOD("get_slow_multiplier"), &FreeCamera3D::get_slow_multiplier);
		ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "slow_multiplier", PROPERTY_HINT_RANGE, "0.01,1,0.01"), "set_slow_multiplier", "get_slow_multiplier");

		ClassDB::bind_method(D_METHOD("set_fast_multiplier", "multiplier"), &FreeCamera3D::set_fast_multiplier);
		ClassDB::bind_method(D_METHOD("get_fast_multiplier"), &FreeCamera3D::get_fast_multiplier);
		ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "fast_multiplier", PROPERTY_HINT_RANGE, "1,20,0.1"), "set_fast_multiplier", "get_fast_multiplier");
	}

private:
	// Internal Methods
	void capture_mouse() {
		if (mouse_captured) {
			return;
		}

		Input *input = Input::get_singleton();

		previous_mouse_mode = input->get_mouse_mode();
		mouse_captured = true;

		input->set_mouse_mode(Input::MouseMode::MOUSE_MODE_CAPTURED);
	}
	void release_mouse() {
		if (!mouse_captured) {
			return;
		}

		mouse_captured = false;
		Input::get_singleton()->set_mouse_mode(previous_mouse_mode);
	}
	void camera_process(double p_delta) {
		Input *input = Input::get_singleton();

		const float delta = (float)p_delta;

		if (delta <= 0.0f) {
			return;
		}

		// Movement Speed Modifiers
		float speed = move_speed;

		if (input->is_physical_key_pressed(Key::SHIFT)) {
			speed *= fast_multiplier;
		}

		if (input->is_physical_key_pressed(Key::CTRL)) {
			speed *= slow_multiplier;
		}

		// Camera Relative Movement
		const Basis basis = get_global_transform().basis.orthonormalized();

		Vector3 direction;

		if (input->is_physical_key_pressed(Key::W)) {
			direction -= basis.get_column(2);
		}

		if (input->is_physical_key_pressed(Key::S)) {
			direction += basis.get_column(2);
		}

		if (input->is_physical_key_pressed(Key::A)) {
			direction -= basis.get_column(0);
		}

		if (input->is_physical_key_pressed(Key::D)) {
			direction += basis.get_column(0);
		}

		if (input->is_physical_key_pressed(Key::E)) {
			direction += Vector3(0.0f, 1.0f, 0.0f);
		}

		if (input->is_physical_key_pressed(Key::Q)) {
			direction -= Vector3(0.0f, 1.0f, 0.0f);
		}

		if (!direction.is_zero_approx()) {
			direction.normalize();
			set_global_position(get_global_position() + direction * speed * delta);
		}

		// Framerate Independent Zoom
		const float zoom_factor = Math::pow(fov_zoom_multiplier, delta * 60.0f);

		const bool zoom_in = input->is_physical_key_pressed(Key::Z);
		const bool zoom_out = input->is_physical_key_pressed(Key::X);

		if (zoom_in != zoom_out) {
			const float new_fov = zoom_in ? get_fov() / zoom_factor : get_fov() * zoom_factor;
			set_fov(CLAMP(new_fov, 1.0f, 179.0f));
		}
	}

	// Handle Routines
	void _notification(int p_what) {
		if (Engine::get_singleton()->is_editor_hint()) {
			return;
		}

		switch (p_what) {
			case NOTIFICATION_READY: {
				const Vector3 global_rotation = get_global_rotation();

				pitch = global_rotation.x;
				yaw = global_rotation.y;

				set_process(true);
				set_process_input(true);
			} break;

			case NOTIFICATION_PROCESS: {
				camera_process(get_process_delta_time());
			} break;

			case NOTIFICATION_EXIT_TREE: {
				release_mouse();
			} break;
		}
	}
	void input(const Ref<InputEvent> &p_event) override {
		Input *input = Input::get_singleton();

		Ref<InputEventMouseButton> mouse_button = p_event;

		if (mouse_button.is_valid() && mouse_button->get_button_index() == MouseButton::RIGHT) {
			if (mouse_button->is_pressed()) {
				capture_mouse();
			} else {
				release_mouse();
			}
			return;
		}

		if (!mouse_captured || input->get_mouse_mode() != Input::MouseMode::MOUSE_MODE_CAPTURED) {
			return;
		}

		Ref<InputEventMouseMotion> mouse_motion = p_event;

		if (mouse_motion.is_valid()) {
			const Vector2 relative = mouse_motion->get_relative_screen_position();

			yaw -= Math::deg_to_rad(relative.x * mouse_sensitivity);
			pitch -= Math::deg_to_rad(relative.y * mouse_sensitivity);

			pitch = CLAMP(pitch, Math::deg_to_rad(-89.0f), Math::deg_to_rad(89.0f));

			set_global_rotation(Vector3(pitch, yaw, 0.0f));
		}
	}

public:
	// Setters/Getters
	void set_move_speed(float p_v) { move_speed = MAX(p_v, 0.0f); }
	float get_move_speed() const { return move_speed; }
	void set_mouse_sensitivity(float p_v) { mouse_sensitivity = MAX(p_v, 0.0f); }
	float get_mouse_sensitivity() const { return mouse_sensitivity; }
	void set_fov_zoom_multiplier(float p_v) { fov_zoom_multiplier = MAX(p_v, 1.001f); }
	float get_fov_zoom_multiplier() const { return fov_zoom_multiplier; }
	void set_slow_multiplier(float p_v) { slow_multiplier = MAX(p_v, 0.0f); }
	float get_slow_multiplier() const { return slow_multiplier; }
	void set_fast_multiplier(float p_v) { fast_multiplier = MAX(p_v, 0.0f); }
	float get_fast_multiplier() const { return fast_multiplier; }
};

// SequenceCamera3D Implementation
class SequenceCamera3D : public Camera3D {
	GDCLASS(SequenceCamera3D, Camera3D);

public:
	SequenceCamera3D() {}

protected:
	static void _bind_methods() {}
};

// Module Routines
void initialize_hm_cams_module(ModuleInitializationLevel p_level) {
	// Avoid Running In Project Settings
	if (Engine::get_singleton()->is_project_manager_hint()) {
		return;
	}

	// Register Class
	if (p_level == MODULE_INITIALIZATION_LEVEL_SCENE) {
		ClassDB::register_class<Handicam3D>();
		ClassDB::register_class<FreeCamera3D>();
		// ClassDB::register_class<SequenceCamera3D>(); /* Not Implemented Yet */
	}
}
void uninitialize_hm_cams_module(ModuleInitializationLevel p_level) {
}
