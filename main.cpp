#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>

using namespace geode::prelude;

class $modify(PhoneToolsUI, EditorUI) {
	struct Fields {
		CCMenu* panel = nullptr;
		CCMenuItemSpriteExtra* toggleBtn = nullptr;
	};

	// Все выбранные объекты (один или несколько)
	std::vector<GameObject*> selected() {
		std::vector<GameObject*> out;
		if (auto arr = this->getSelectedObjects()) {
			for (auto obj : CCArrayExt<GameObject*>(arr)) out.push_back(obj);
		}
		return out;
	}

	CCMenuItemSpriteExtra* makeBtn(char const* text, std::function<void()> cb) {
		auto spr = ButtonSprite::create(text, 50, true, "bigFont.fnt", "GJ_button_04.png", 30.f, 0.5f);
		spr->setScale(0.6f);
		return CCMenuItemExt::createSpriteExtra(spr, [cb](CCMenuItemSpriteExtra*) { cb(); });
	}

	void nudge(float dx, float dy) {
		auto step = static_cast<float>(Mod::get()->getSettingValue<double>("move-step"));
		for (auto obj : this->selected()) {
			this->moveObject(obj, CCPoint{dx * step, dy * step});
		}
	}

	void rotateSel(float deg) {
		for (auto obj : this->selected()) {
			obj->setRotation(obj->getRotation() + deg);
		}
	}

	void flipSel(bool x) {
		for (auto obj : this->selected()) {
			if (x) obj->setScaleX(-obj->getScaleX());
			else obj->setScaleY(-obj->getScaleY());
		}
	}

	void groupSel(bool add) {
		int id = static_cast<int>(Mod::get()->getSettingValue<int64_t>("group-id"));
		for (auto obj : this->selected()) {
			if (add) obj->addToGroup(id);
			else obj->removeFromGroup(id);
		}
		this->updateButtons();
	}

	bool init(LevelEditorLayer* lel) {
		if (!EditorUI::init(lel)) return false;

		auto opacity = static_cast<GLubyte>(Mod::get()->getSettingValue<int64_t>("panel-opacity"));

		// Панель с кнопками слева
		auto panel = CCMenu::create();
		panel->setID("phone-tools-panel"_spr);
		panel->setPosition({0, 0});
		panel->setVisible(false);
		this->addChild(panel, 100);
		m_fields->panel = panel;

		struct Entry { char const* label; std::function<void()> action; };
		std::vector<Entry> entries = {
			{"Sel All",  [this] { this->selectAll(); }},
			{"Desel",    [this] { this->deselectAll(); }},
			{"Copy",     [this] { this->onCopy(nullptr); }},
			{"Paste",    [this] { this->onPaste(nullptr); }},
			{"Dupl",     [this] { this->onDuplicate(nullptr); }},
			{"Delete",   [this] { this->onDeleteSelected(nullptr); }},
			{"Rot +45",  [this] { this->rotateSel(45.f); }},
			{"Rot -45",  [this] { this->rotateSel(-45.f); }},
			{"Rot +90",  [this] { this->rotateSel(90.f); }},
			{"Flip X",   [this] { this->flipSel(true); }},
			{"Flip Y",   [this] { this->flipSel(false); }},
			{"Left",     [this] { this->nudge(-1, 0); }},
			{"Right",    [this] { this->nudge(1, 0); }},
			{"Up",       [this] { this->nudge(0, 1); }},
			{"Down",     [this] { this->nudge(0, -1); }},
			{"+Group",   [this] { this->groupSel(true); }},
			{"-Group",   [this] { this->groupSel(false); }},
		};

		auto winSize = CCDirector::get()->getWinSize();
		float x = 40.f;
		float y = winSize.height - 60.f;
		int col = 0;
		for (auto& e : entries) {
			auto btn = this->makeBtn(e.label, e.action);
			btn->setPosition({x + col * 62.f, y});
			btn->setOpacity(opacity);
			panel->addChild(btn);
			y -= 26.f;
			if (y < 50.f) { y = winSize.height - 60.f; col++; }
		}

		// Кнопка открытия/закрытия панели
		auto toggleSpr = ButtonSprite::create("Tools", 50, true, "bigFont.fnt", "GJ_button_01.png", 30.f, 0.5f);
		toggleSpr->setScale(0.6f);
		auto toggle = CCMenuItemExt::createSpriteExtra(toggleSpr, [this](CCMenuItemSpriteExtra*) {
			auto p = m_fields->panel;
			p->setVisible(!p->isVisible());
		});
		toggle->setPosition({40.f, winSize.height - 30.f});
		auto toggleMenu = CCMenu::create();
		toggleMenu->setPosition({0, 0});
		toggleMenu->addChild(toggle);
		this->addChild(toggleMenu, 101);
		m_fields->toggleBtn = toggle;

		return true;
	}
};

