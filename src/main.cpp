#include <Geode/Geode.hpp>
#include <Geode/modify/EditorPauseLayer.hpp>
#include <algorithm>
#include <climits>
#include <cmath>
#include <random>
#include <unordered_set>
#include <vector>
#include "themes.hpp"

using namespace geode::prelude;

static constexpr float GRID = 30.f;

static int64_t cellKey(int x, int y) {
	return (static_cast<int64_t>(x) << 32) ^ static_cast<uint32_t>(y);
}

struct Ctx {
	LevelEditorLayer* lel;
	Theme const& th;
	bool useColors;
	std::mt19937 rng{std::random_device{}()};
	int placed = 0;
	CCArray* created = CCArray::create();

	Ctx(LevelEditorLayer* l, Theme const& t, bool colors) : lel(l), th(t), useColors(colors) {}

	double r() { return std::uniform_real_distribution<double>(0, 1)(rng); }
	float range(float a, float b) { return a + (b - a) * static_cast<float>(r()); }
	int pick(std::vector<int> const& v) { return v[rng() % v.size()]; }

	GameObject* place(int id, CCPoint pos, float scale, float rot, int chOffset, bool behind) {
		// noUndo = true: we add ONE undo step for the whole batch at the end
		auto o = lel->createObject(id, pos, true);
		if (!o) return nullptr;
		o->setScale(scale);
		o->setRotation(rot);
		if (useColors) {
			int ch = th.baseCh + chOffset;
			if (o->m_baseColor) o->m_baseColor->m_colorID = ch;
			if (o->m_detailColor) o->m_detailColor->m_colorID = ch + 1;
		}
		if (behind) o->m_zLayer = ZLayer::B2;
		created->addObject(o);
		placed++;
		return o;
	}

	float edgeScale() { return 1.f + range(-th.edgeScaleJitter, th.edgeScaleJitter) * .5f; }
};

static int autoDeco(LevelEditorLayer* lel, Theme const& th, double density, bool useColors) {
	if (!lel || !lel->m_objects) return 0;
	Ctx c(lel, th, useColors);

	std::unordered_set<int64_t> solid;
	std::vector<std::pair<int, int>> cells;
	int minX = INT_MAX, maxX = INT_MIN, minY = INT_MAX, maxY = INT_MIN;

	for (auto obj : CCArrayExt<GameObject*>(lel->m_objects)) {
		if (!obj || obj->m_objectType != GameObjectType::Solid) continue;
		int cx = static_cast<int>(std::floor(obj->getPositionX() / GRID));
		int cy = static_cast<int>(std::floor(obj->getPositionY() / GRID));
		if (!solid.insert(cellKey(cx, cy)).second) continue;
		cells.emplace_back(cx, cy);
		minX = std::min(minX, cx); maxX = std::max(maxX, cx);
		minY = std::min(minY, cy); maxY = std::max(maxY, cy);
	}
	if (cells.empty()) return 0;

	// ---- Edge decoration ----
	for (auto [cx, cy] : cells) {
		float x = cx * GRID + GRID / 2, y = cy * GRID + GRID / 2;
		float off = GRID / 2 + 7.5f;

		if (!solid.count(cellKey(cx, cy + 1)) && !th.top.empty() && c.r() <= density) {
			c.place(c.pick(th.top), {x, y + off}, c.edgeScale(), 0, 0, false);
			if (th.glitch && c.r() < .15) { // weirdcore: a misplaced duplicate
				c.place(c.pick(th.top), {x + c.range(-40, 40), y + off + c.range(10, 60)},
				        c.range(.5f, 1.5f), c.range(-20, 20), 1, false);
			}
		}
		if (!solid.count(cellKey(cx, cy - 1)) && !th.hang.empty() && c.r() <= density * .6) {
			c.place(c.pick(th.hang), {x, y - off}, c.edgeScale(), 180, 2, false);
		}
		for (int dir : {-1, 1}) {
			if (!solid.count(cellKey(cx + dir, cy)) && !th.side.empty() && c.r() <= density * .5) {
				c.place(c.pick(th.side), {x + dir * off, y}, c.edgeScale(), dir * -90.f, 0, false);
			}
		}
	}

	// ---- Background scatter (stars, embers, eyes, planets...) ----
	float pad = 8 * GRID;
	float x0 = minX * GRID - pad, x1 = (maxX + 1) * GRID + pad;
	float y0 = minY * GRID - pad, y1 = (maxY + 1) * GRID + pad * 2;

	auto isFree = [&](CCPoint p) {
		return !solid.count(cellKey(
			static_cast<int>(std::floor(p.x / GRID)),
			static_cast<int>(std::floor(p.y / GRID))
		));
	};

	int nSmall = static_cast<int>(cells.size() * th.floaterDensity * density);
	int nBig = std::max(1, static_cast<int>(cells.size() * th.bigDensity * density));

	for (int i = 0; i < nSmall && !th.floaters.empty(); i++) {
		CCPoint p{c.range(x0, x1), c.range(y0, y1)};
		if (!isFree(p)) continue;
		c.place(c.pick(th.floaters), p, c.range(th.scaleMin, th.scaleMax),
		        th.randomRotation ? c.range(0, 360) : 0, 1, true);
	}
	for (int i = 0; i < nBig && !th.big.empty(); i++) {
		CCPoint p{c.range(x0, x1), c.range(y0, y1)};
		if (!isFree(p)) continue;
		auto o = c.place(c.pick(th.big), p, c.range(th.bigScaleMin, th.bigScaleMax),
		                 th.randomRotation ? c.range(0, 360) : 0, 3, true);
		if (o) o->m_zLayer = ZLayer::B3; // furthest back
	}

	// One undo step for the whole batch.
	if (c.created->count() > 0) {
		lel->addToUndoList(UndoObject::createWithArray(c.created, UndoCommand::Paste), false);
	}
	return c.placed;
}

class ThemePopup : public Popup {
protected:
	LevelEditorLayer* m_lel = nullptr;

	bool init(LevelEditorLayer* lel) {
		if (!Popup::init(320.f, 200.f)) return false;
		m_lel = lel;
		this->setTitle("Auto Deco Theme");

		auto const& list = themes();
		for (size_t i = 0; i < list.size(); i++) {
			auto spr = ButtonSprite::create(list[i].name, 120, true, "bigFont.fnt", "GJ_button_01.png", 30.f, .6f);
			auto btn = CCMenuItemExt::createSpriteExtra(spr, [this, i](CCMenuItemSpriteExtra*) {
				auto const& th = themes()[i];
				double density = Mod::get()->getSettingValue<double>("density");
				bool colors = Mod::get()->getSettingValue<bool>("use-color-channels");
				int n = autoDeco(m_lel, th, density, colors);
				std::string msg = fmt::format("{}: placed {} objects", th.name, n);
				Notification::create(msg, NotificationIcon::Success)->show();
				this->onClose(nullptr);
			});
			float col = static_cast<float>(i % 2);
			float row = static_cast<float>(i / 2);
			m_buttonMenu->addChildAtPosition(btn, Anchor::Center, ccp((col - .5f) * 135.f, 35.f - row * 40.f));
		}
		return true;
	}

public:
	static ThemePopup* create(LevelEditorLayer* lel) {
		auto ret = new ThemePopup();
		if (ret->init(lel)) {
			ret->autorelease();
			return ret;
		}
		delete ret;
		return nullptr;
	}
};

class $modify(AutoDecoPauseLayer, EditorPauseLayer) {
	bool init(LevelEditorLayer* lel) {
		if (!EditorPauseLayer::init(lel)) return false;

		// Own menu, so we don't depend on the node-ids mod.
		auto menu = CCMenu::create();
		menu->setPosition({0.f, 0.f});
		menu->setID("auto-deco-menu"_spr);

		auto spr = ButtonSprite::create("Deco", "bigFont.fnt", "GJ_button_04.png", .6f);
		auto btn = CCMenuItemExt::createSpriteExtra(spr, [this](CCMenuItemSpriteExtra*) {
			if (auto popup = ThemePopup::create(m_editorLayer)) popup->show();
		});
		btn->setID("auto-deco-button"_spr);

		auto win = CCDirector::get()->getWinSize();
		btn->setPosition({win.width - 50.f, 35.f});
		menu->addChild(btn);
		this->addChild(menu, 100);
		return true;
	}
};
