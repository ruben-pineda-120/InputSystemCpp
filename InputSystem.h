#pragma once
#include "InputConsts.h"
#include <iostream>
#include <mutex>
#include <sstream>
#include <functional>
#include <list>
#include <map>

class InputSystem {
public:
	class KeyBinding {
		friend class InputSystem;
	public:
		typedef std::function<void()> OnKeyPress;
	private:
		int _key;
		OnKeyPress _onKeyPress;
		KeyBinding(int key, OnKeyPress onKeyPress);
		~KeyBinding();
	};

	typedef std::list<KeyBinding*> KeyBindingList;
	typedef std::map<int, KeyBindingList> KeyBindingMap;

	InputSystem();
	~InputSystem();

	KeyBinding* AddListener(int key, KeyBinding::OnKeyPress onKeyPress);
	void RemoveAndDeleteListene(KeyBinding* keyBinding);

	void StartListener();
	void StopListener();
private:
	enum State {
		Starting = 0,
		Listening = 1,
		Stopping = 2,
		Stopped = 3,
	};

	State _state = Stopped;

	std::mutex _classMutex;
	KeyBindingMap _keyBindingMap;

	void ListenLoop();
};
