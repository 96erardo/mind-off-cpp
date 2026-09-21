#include "Transition.h"

void Transition::init(const sf::RenderWindow& window, Scene* currentScene, Scene* nextScene) {
	m_firstFrame.resize(window.getSize());
	m_lastFrame.resize(window.getSize());

	m_firstFrame.setView(window.getView());
	m_lastFrame.setView(window.getView());

	m_firstFrame.clear(sf::Color::Black);
	m_lastFrame.clear(sf::Color::Black);

	if (currentScene) {
		currentScene->render(m_firstFrame);
	}
	if (nextScene) {
		nextScene->update();
		nextScene->render(m_lastFrame);
	}

	m_firstFrame.display();
	m_lastFrame.display();
}

void Transition::start() {
	m_status = Transition::Status::Started;
}

void Transition::end() {
	m_status = Transition::Status::Finished;
}

bool Transition::started() {
	return m_status == Transition::Status::Started;
}

bool Transition::finished() {
	return m_status == Transition::Status::Finished;
}