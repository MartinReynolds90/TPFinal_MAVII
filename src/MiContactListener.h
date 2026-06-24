#pragma once
#include "iostream"
#include "BodyInfo.h"
#include <box2d/b2_contact.h>
#include <box2d/b2_world_callbacks.h>

using namespace std;

class MiContactListener : public b2ContactListener
{
public:
	void BeginContact(b2Contact*) override;
	//void EndContact(b2Contact*) override;
};

