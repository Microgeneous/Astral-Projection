#include <Geode/modify/LevelInfoLayer.hpp>
#include <Geode/modify/LevelListLayer.hpp>

using namespace geode::prelude;

class $modify(LevelInfoLayer) {
	bool init(GJGameLevel* level, bool a1) {
		if (!LevelInfoLayer::init(level, a1)) return false;

		const int starCount = level->m_stars.value();
		if (starCount < 1) return true;

		const bool isPlat = level->isPlatformer();
		CCSprite* progressInside = nullptr;
		CCNode* progressBarForPositioning = nullptr;

		if (!isPlat) {
			CCSprite* progressBar = typeinfo_cast<CCSprite*>(getChildByID("normal-mode-bar"));
			if (!progressBar) return true;
			progressBarForPositioning = progressBar;

			progressInside = progressBar->getChildByType<CCSprite*>(0);
			if (!progressInside) return true;
		} else {
			if (CCSprite* progressBar = typeinfo_cast<CCSprite*>(getChildByID("best-mode-bar"))) {
				progressBarForPositioning = progressBar;
				progressInside = progressBar->getChildByType<CCSprite*>(0);
			}
		}

		const float winSizeWidth = CCDirector::get()->getWinSize().width;
		CCDictionary* statDict = GameStatsManager::get()->m_playerStats;
		const int currProg = level->m_normalPercent.value();
		const int countToAdd = currProg < 100 ? starCount : 0;
		const std::string& type = isPlat ? "Moon" : "Star";
		const float bestYPosition = progressInside && progressInside->getParent() ? progressInside->getParent()->getPositionY() : 136.f;

		CCLabelBMFont* projectedStarsLabel = CCLabelBMFont::create("-", "bigFont.fnt");
		projectedStarsLabel->setColor({255, 255, 255});
		projectedStarsLabel->setZOrder(10);
		if (progressBarForPositioning) {
			projectedStarsLabel->setAnchorPoint({1, 0});
			projectedStarsLabel->setPosition({ progressBarForPositioning->boundingBox().getMaxX() - 5.f, progressBarForPositioning->boundingBox().getMaxY() + 2.f });
			projectedStarsLabel->setScale(0.235f);
		} else {
			projectedStarsLabel->setAnchorPoint({0, 0.5});
			projectedStarsLabel->setPosition({ (winSizeWidth / 2) + 133.5f, bestYPosition });
			projectedStarsLabel->setScale(0.4f);
		}
		projectedStarsLabel->setID("stars-label"_spr);

		bool showStarSprite = false;
		bool showOutline = false;

		if (!isPlat || (progressInside && isPlat)) {
			showStarSprite = true;
			if (currProg > 99) {
				projectedStarsLabel->setColor(!isPlat ? ccYELLOW : ccColor3B{0, 128, 255});
				if (progressInside) progressInside->setColor(!isPlat ? ccYELLOW : ccColor3B{0, 128, 255});
			} else if (currProg <= 90) {
				showOutline = true;
			}
		} else if (isPlat && !progressInside) {
			if (currProg > 99) {
				showStarSprite = true;
			} else {
				showOutline = true;
			}
		}

		CCSprite* starSpriteOutline = CCSprite::create(fmt::format("{}Outline.png"_spr, utils::string::toLower(type)).c_str());
		starSpriteOutline->setPosition({ (winSizeWidth / 2) + 118, bestYPosition});
		starSpriteOutline->setAnchorPoint({ 0.5f, 0.5f });
		starSpriteOutline->setScale(0.5f);
		starSpriteOutline->setZOrder(3);
		starSpriteOutline->setID("stars-sprite-outline"_spr);

		const int potentialTotalOfStat = numFromString<int>((isPlat ? statDict->valueForKey("28") : statDict->valueForKey("6"))->getCString()).unwrapOr(0) + countToAdd;
		projectedStarsLabel->setString((Mod::get()->getSettingValue<bool>("commas") ? GameToolbox::pointsToString(potentialTotalOfStat) : numToString(potentialTotalOfStat)).c_str());

		unsigned int particleAmount = 5;

		if (currProg > 99) particleAmount = 25;
		else if (currProg > 5 && (!isPlat || (progressInside && isPlat))) particleAmount = currProg / 2;
		else if (!progressInside && isPlat) particleAmount = 0;

		const float units = static_cast<float>(currProg) * (234.f / 100.f);
		const CCPoint desiredPosition = CCPoint{(winSizeWidth / 2) - 118 + units, bestYPosition};

		CCSprite* starSprite = CCSprite::createWithSpriteFrameName(fmt::format("GJ_big{}_001.png", type).c_str());
		starSprite->setPosition(desiredPosition);
		starSprite->setAnchorPoint({ 0.5f, 0.5f });
		starSprite->setScale(0.5f);
		starSprite->setZOrder(3);
		starSprite->setID("stars-sprite"_spr);

		CCParticleSystemQuad* particles = GameToolbox::particleFromString(fmt::format("100a-1a1a1a33a0a360a20a5a10a10a0a0a0a0a0a0a15a5a0a360a1a1a1a1a1a1a1a0a5a0a0a360a1a1a1a1a1a1a0a0a0a0a0a0a100a0a0a0a0a0a0a2a1a0a0a0a{}a0a0a0a0a0a0a0a0a0a0a5a0a5a0", isPlat ? 101 : 4), CCParticleSystemQuad::create(), false);
		particles->setTotalParticles(particleAmount / 2);
		particles->setPosition(desiredPosition + (isPlat ? (level->m_normalPercent.value() > 99 ? CCPoint{0, 0} : CCPoint{-2, 0}) : CCPoint{0, 0}));
		particles->setAnchorPoint({ 0.5f, 0.5f });
		particles->setScale(0.5f);
		particles->setZOrder(3);
		particles->setID("stars-particles"_spr);

		starSprite->setVisible(showStarSprite);
		starSpriteOutline->setVisible(showOutline);

		addChild(particles);
		addChild(starSprite);
		addChild(starSpriteOutline);
		addChild(projectedStarsLabel);
		
		return true;
	}
};

class $modify(MyLevelListLayer, LevelListLayer) {
	void stupidScheduler() {	
		CCNode* bar = this->getChildByID("progress-bar-label");	
		if (!bar) return;
		bar->runAction(CCRepeatForever::create(CCMoveTo::create(0.f, CCPoint{-20260807.f, -20260807.f})));
		bar->runAction(CCRepeatForever::create(CCTintTo::create(0.f, 0, 0, 0)));
		bar->runAction(CCRepeatForever::create(CCScaleTo::create(0.f, 0.f)));
		bar->runAction(CCRepeatForever::create(CCFadeTo::create(0.f, 0)));
	}
	void addProjectionFrameAndParticles(const bool diamondsCompleted) {
		if (!Mod::get()->getSettingValue<bool>("levelLists")) return;
		if (!m_levelList || m_levelList->m_listType == GJLevelType::Editor || m_levelList->m_diamonds < 1) return;
		if (!m_list || !m_list->m_listView || !m_list->m_listView->m_tableView || !m_list->m_listView->m_tableView->m_cellArray || !typeinfo_cast<LevelCell*>(m_list->m_listView->m_tableView->m_cellArray->objectAtIndex(0))) return;
		const float currProg = (static_cast<float>(m_levelList->completedLevels()) * 1.f) / (static_cast<float>(m_levelList->m_levelsToClaim) * 1.f) * 100.f;

		unsigned int particleAmount = 5;
		if (currProg > 99.f) particleAmount = 25;
		else if (currProg > 5.f) particleAmount = static_cast<int>(currProg) / 2;

		// log::info("currProg: {}", currProg);
		// log::info("particleAmount: {}", particleAmount);

		CCParticleSystemQuad* particles = GameToolbox::particleFromString(fmt::format("100a-1a1a1a33a0a360a20a5a10a10a0a0a0a0a0a0a15a5a0a360a1a1a1a1a1a1a1a0a5a0a0a360a1a1a1a1a1a1a0a0a0a0a0a0a100a0a0a0a0a0a0a2a1a0a0a0a{}a0a0a0a0a0a0a0a0a0a0a5a0a5a0", 51), CCParticleSystemQuad::create(), false);
		particles->setTotalParticles(particleAmount / 2);
		particles->setAnchorPoint({ 0.5f, 0.5f });
		particles->setScale(0.5f);
		particles->setID("diamonds-particles"_spr);

		CCSprite* diamondOutline = diamondsCompleted ? CCSprite::createWithSpriteFrameName("GJ_diamondsIcon_001.png") : CCSprite::create("diamondOutline.png"_spr);
		diamondOutline->setAnchorPoint({ 0.5f, 0.5f });
		if (!diamondsCompleted) diamondOutline->setScale(0.5f);
		else if (m_list->m_listView->m_tableView->m_cellArray->count() != m_levelList->completedLevels()) diamondOutline->setOpacity(192);
		diamondOutline->setID("diamonds-frame"_spr);

		if (CCNode* progressBar = this->getChildByID("progress-bar"); progressBar && progressBar->getChildByType(0)) {
			CCNode* innerProgress = progressBar->getChildByType(0);
			progressBar->addChild(particles);
			particles->setPosition({innerProgress->boundingBox().getMaxX(), innerProgress->getContentHeight() / 2.f});
			particles->setZOrder(innerProgress->getZOrder() + 1);

			progressBar->addChild(diamondOutline);
			diamondOutline->setPosition({innerProgress->boundingBox().getMaxX(), innerProgress->getContentHeight() / 2.f});
			diamondOutline->setZOrder(particles->getZOrder() + 1);
		}
	}
	void addStatsIfNotDoneAlready() {
		if (!Mod::get()->getSettingValue<bool>("levelLists")) return;
		if (!m_levelList || m_levelList->m_listType == GJLevelType::Editor || m_levelList->m_diamonds < 1) return;
		if (!m_list || !m_list->m_listView || !m_list->m_listView->m_tableView || !m_list->m_listView->m_tableView->m_cellArray || !typeinfo_cast<LevelCell*>(m_list->m_listView->m_tableView->m_cellArray->objectAtIndex(0))) return;

		MyLevelListLayer::stupidScheduler();
		if (CCNode* foo = this->getChildByID("projections"_spr); foo || this->getUserFlag("added-projection"_spr)) {
			MyLevelListLayer::addProjectionFrameAndParticles(GameStatsManager::get()->hasClaimedListReward(m_levelList));
			return;
		}

		CCDictionary* statDict = GameStatsManager::get()->m_playerStats;
		int starsToGet = 0, moonsToGet = 0, platformerLevels = 0, classicLevels = 0, completedPlatformerLevels = 0, completedClassicLevels = 0;

		for (const LevelCell* levelCell : m_list->m_listView->m_tableView->m_cellArray->asExt<LevelCell>()) {
			if (!levelCell || !levelCell->m_level || levelCell->m_level->m_stars.value() < 1) continue;
			const bool hasCompleted = GameStatsManager::get()->hasCompletedOnlineLevel(levelCell->m_level->m_levelID.value());
			// log::info("{} by {} of {} star(s) is completed: {}", levelCell->m_level->m_levelName, levelCell->m_level->m_creatorName, levelCell->m_level->m_stars.value(), hasCompleted);
			if (levelCell->m_level->isPlatformer()) {
				if (!hasCompleted) moonsToGet += levelCell->m_level->m_stars.value();
				else completedPlatformerLevels++;
				platformerLevels++;
			} else {
				if (!hasCompleted) starsToGet += levelCell->m_level->m_stars.value();
				else completedClassicLevels++;
				classicLevels++;
			}
		}

		const int futureMoons = numFromString<int>(statDict->valueForKey("28")->getCString()).unwrapOr(0) + moonsToGet, futureStars = numFromString<int>(statDict->valueForKey("6")->getCString()).unwrapOr(0) + starsToGet, futureDias = numFromString<int>(statDict->valueForKey("13")->getCString()).unwrapOr(0) + m_levelList->m_diamonds;
		const bool moonsCompleted = moonsToGet == 0 && completedPlatformerLevels > 0, starsCompleted = starsToGet == 0 && completedClassicLevels > 0, diamondsCompleted = GameStatsManager::get()->hasClaimedListReward(m_levelList);

		// log::info("moonsToGet: {}", moonsToGet);
		// log::info("completedPlatformerLevels: {}", completedPlatformerLevels);
		// log::info("platformerLevels: {}", platformerLevels);
		// log::info("starsToGet: {}", starsToGet);
		// log::info("completedClassicLevels: {}", completedClassicLevels);
		// log::info("classicLevels: {}", classicLevels);
		// log::info("moonsCompleted: {}", moonsCompleted);
		// log::info("starsCompleted: {}", starsCompleted);

		CCNodeRGBA* moonContainer = CCNodeRGBA::create();
		CCNodeRGBA* starContainer = CCNodeRGBA::create();
		CCNodeRGBA* diamContainer = CCNodeRGBA::create();

		CCSprite* futureMoonsSprite = moonsCompleted ? CCSprite::createWithSpriteFrameName("GJ_bigMoon_001.png") : CCSprite::create("moonOutline.png"_spr);
		CCSprite* futureStarsSprite = starsCompleted ? CCSprite::createWithSpriteFrameName("GJ_bigStar_001.png") : CCSprite::create("starOutline.png"_spr);
		CCSprite* futureDiasSprite = diamondsCompleted ? CCSprite::createWithSpriteFrameName("GJ_diamondsIcon_001.png") : CCSprite::create("diamondOutline.png"_spr);

		const bool commas = Mod::get()->getSettingValue<bool>("commas");
		CCLabelBMFont* futureMoonsLabel = CCLabelBMFont::create((commas ? static_cast<std::string>(GameToolbox::pointsToString(futureMoons)) : numToString(futureMoons)).c_str(), "bigFont.fnt");
		CCLabelBMFont* futureStarsLabel = CCLabelBMFont::create((commas ? static_cast<std::string>(GameToolbox::pointsToString(futureStars)) : numToString(futureStars)).c_str(), "bigFont.fnt");
		CCLabelBMFont* futureDiasLabel = CCLabelBMFont::create((commas ? static_cast<std::string>(GameToolbox::pointsToString(futureDias)) : numToString(futureDias)).c_str(), "bigFont.fnt");

		futureMoonsLabel->setColor(moonsCompleted && platformerLevels > 1 ? ccColor3B{0, 255, 255} : ccColor3B{255, 255, 255});
		futureMoonsLabel->setAnchorPoint({0, 0.5});
		futureMoonsLabel->setScale(0.4f);
		futureMoonsLabel->setZOrder(10);

		futureStarsLabel->setColor(starsCompleted && classicLevels > 1 ? ccYELLOW : ccColor3B{255, 255, 255});
		futureStarsLabel->setAnchorPoint({0, 0.5});
		futureStarsLabel->setScale(0.4f);
		futureStarsLabel->setZOrder(10);

		futureDiasLabel->setColor(diamondsCompleted ? ccColor3B{0, 128, 255} : ccColor3B{255, 255, 255});
		futureDiasLabel->setAnchorPoint({0, 0.5});
		futureDiasLabel->setScale(0.4f);
		futureDiasLabel->setZOrder(10);

		moonContainer->addChild(futureMoonsSprite);
		moonContainer->addChild(futureMoonsLabel);
		moonContainer->setLayout(RowLayout::create());
		moonContainer->setScale(.5f);
		moonContainer->setContentWidth(200.f);
		moonContainer->updateLayout();
		moonContainer->setCascadeOpacityEnabled(true);
		moonContainer->setCascadeColorEnabled(true);
		moonContainer->setID("moon-projection"_spr);

		starContainer->addChild(futureStarsSprite);
		starContainer->addChild(futureStarsLabel);
		starContainer->setLayout(RowLayout::create());
		starContainer->setScale(.5f);
		starContainer->setContentWidth(200.f);
		starContainer->updateLayout();
		starContainer->setCascadeOpacityEnabled(true);
		starContainer->setCascadeColorEnabled(true);
		starContainer->setID("star-projection"_spr);

		diamContainer->addChild(futureDiasSprite);
		diamContainer->addChild(futureDiasLabel);
		diamContainer->setLayout(RowLayout::create());
		diamContainer->setScale(.5f);
		diamContainer->setContentWidth(200.f);
		diamContainer->updateLayout();
		diamContainer->setCascadeOpacityEnabled(true);
		diamContainer->setCascadeColorEnabled(true);
		diamContainer->setID("diamond-projection"_spr);

		CCNodeRGBA* ultimateContainer = CCNodeRGBA::create();
		ultimateContainer->setAnchorPoint({.5, .5});
		if (classicLevels > 0) ultimateContainer->addChild(starContainer);
		if (platformerLevels > 0) ultimateContainer->addChild(moonContainer);
		ultimateContainer->addChild(diamContainer);
		ultimateContainer->setLayout(RowLayout::create()->setGap(15.f));
		ultimateContainer->setScale(.25f);
		ultimateContainer->setContentWidth(650.f);
		ultimateContainer->updateLayout();
		ultimateContainer->setCascadeOpacityEnabled(true);
		ultimateContainer->setCascadeColorEnabled(true);
		ultimateContainer->setID("projections"_spr);

		this->addChild(ultimateContainer);

		if (CCLabelBMFont* progressLabel = typeinfo_cast<CCLabelBMFont*>(this->getChildByID("progress-bar-label")); progressLabel) {
			progressLabel->setVisible(false);

			CCLabelBMFont* label = CCLabelBMFont::create(progressLabel->getString(), progressLabel->getFntFile());
			label->setID(fmt::format("{}"_spr, progressLabel->getID()));

			ultimateContainer->addChild(label);
			ultimateContainer->updateLayout();
		}

		if (CCNode* progressBar = this->getChildByID("progress-bar"); progressBar) {
			ultimateContainer->setPosition(progressBar->getPosition());
			ultimateContainer->setPositionY(ultimateContainer->getPositionY() + .5f);
			ultimateContainer->setZOrder(progressBar->getZOrder() + 2);
		}

		MyLevelListLayer::addProjectionFrameAndParticles(diamondsCompleted);
		this->setUserFlag("added-projection"_spr, true);
	}
	void loadLevelsFinished(cocos2d::CCArray* p0, char const* p1, int p2) {
		LevelListLayer::loadLevelsFinished(p0, p1, p2);
		// log::info("this->m_cached: {}", this->m_cached);
		// if (this->m_cached) return;
		MyLevelListLayer::addStatsIfNotDoneAlready();
	}
	void onEnter() {
		LevelListLayer::onEnter();
		// log::info("this->m_cached: {}", this->m_cached);
		// if (!this->m_cached) return;
		MyLevelListLayer::addStatsIfNotDoneAlready();
	}
};