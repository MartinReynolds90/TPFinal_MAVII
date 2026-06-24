#include "MiContactListener.h"


void MiContactListener::BeginContact(b2Contact* contact) {

	BodyInfo* infoA = (BodyInfo*)contact->GetFixtureA()->GetUserData().pointer;
	BodyInfo* infoB = (BodyInfo*)contact->GetFixtureB()->GetUserData().pointer;

	if (infoA && infoB) {
		if (infoA->tipo == 0 && infoB->tipo == 1){
			//std::cout << "la nave colisiono con la roca" << endl;
			
		}
		else if (infoB->tipo == 1 && infoA->tipo == 0) {
			//std::cout << "la roca colisiono con la nave" << endl;

		}
		else if (infoA->tipo == 0 && infoB->tipo == 2) {
			//std::cout << "la nave colisiono con una polataforma" << endl;

		}
		else if (infoB->tipo == 2 && infoA->tipo == 0) {
			//std::cout << "una plataforma colisiono con la nave" << endl;

		}
		else if (infoA->tipo == 0 && infoB->tipo == 3) {
			//std::cout << "la nave colisiono con un esqueleto" << endl;

		}
		else if (infoB->tipo == 3 && infoA->tipo == 0) {
			//std::cout << "un esqueleto colisiono con la nave" << endl;

		}
		else {
			//cout << "colision entre tipos que no son la nave " <<infoA->tipo<< "y" << infoB->tipo<< endl;
		}
	}
} 

//cout << "A tipo " << infoA->tipo << endl;
//cout << "B tipo " << infoB->tipo << endl;