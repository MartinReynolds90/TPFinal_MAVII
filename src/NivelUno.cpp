#include "NivelUno.h"


void NivelUno::load(b2World* phyWorld) {


    firstObstacleBody = Box2DHelper::CreateRectangularStaticBody(phyWorld, 45, 5);
    firstObstacleBody->SetTransform(b2Vec2(50.0f, 80.0f), 0.0f);
    secondObstacleBody = Box2DHelper::CreateRectangularDynamicBody(phyWorld, 2, 45, 1.0f, 0.5f, 0.3f);
    secondObstacleBody->SetTransform(b2Vec2(20.0f, 90.0f), 0.0f);
    thirdObstacleBody = Box2DHelper::CreateRectangularDynamicBody(phyWorld, 3, 3, 1.0f, 0.5f, 0.3f);
    thirdObstacleBody->SetTransform(b2Vec2(60.0f, 60.0f), 0.0f);
    fourthObstacleBody = Box2DHelper::CreateCircularKinematicBody(phyWorld, 5.0);
    fourthObstacleBody->SetTransform(b2Vec2(15.0f, 25.0f), 0.0f);
    fifthObstacleBody = Box2DHelper::CreateRectangularStaticBody(phyWorld, 3.0, 4.0f);
    fifthObstacleBody->SetTransform(b2Vec2(30.0f, 27.0f), 0.0f);

    naveBody = Box2DHelper::CreateCircularDynamicBody(phyWorld, 3.0, 0.5, 0.0, 0.5);
    naveBody->SetTransform(b2Vec2(50.0, 50.0), 0.0f);
   
    rocaBody = Box2DHelper::CreateRectangularDynamicBody(phyWorld, 1.8f, 1.8f, 3.0f, 1.0f, 0.2f); //<<<<<<<<<<<<<<<<<<<<<<<<<<ROCA
    rocaBody->SetTransform(b2Vec2(50.0f, 40.0f), 0.0f);
 
    firstBody = Box2DHelper::CreateRectangularDynamicBody(phyWorld, 2, 2, 1.0f, 0.5, 0.3f);//torso
    firstBody->SetTransform(b2Vec2(10.0f+50, 75.0f - 25), 0.0f);

    secondBody = Box2DHelper::CreateRectangularDynamicBody(phyWorld, 1, 1, 1.0f, 0.5, 0.3f);//cabeza
    secondBody->SetTransform(b2Vec2(10.0f+50, 73.25f - 25), 0.0f);

    thirdBody = Box2DHelper::CreateRectangularDynamicBody(phyWorld, 2.5, 0.5, 1.0f, 0.5f, 0.3f);
    thirdBody->SetTransform(b2Vec2(7.25f + 50, 74.0f - 25), 0.0f);

    fourthBody = Box2DHelper::CreateRectangularDynamicBody(phyWorld, 2.5, 0.5, 1.0f, 0.5f, 0.3f);
    fourthBody->SetTransform(b2Vec2(12.75f + 50, 74.0f - 25), 0.0f);

    fifthBody = Box2DHelper::CreateRectangularDynamicBody(phyWorld, 0.5, 3, 5.0f, 0.5f, 0.3f);
    fifthBody->SetTransform(b2Vec2(9.25f + 50, 77.5f - 25), 0.0f);

    sixthBody = Box2DHelper::CreateRectangularDynamicBody(phyWorld, 0.5, 3, 5.0f, 0.5f, 0.3f);
    sixthBody->SetTransform(b2Vec2(10.75f + 50, 77.5f - 25), 0.0f);

    groundBody = Box2DHelper::CreateRectangularStaticBody(phyWorld, 300, 10);//suelo
    groundBody->SetTransform(b2Vec2(150.0f, 0.0f), 0.0f);

    upBody = Box2DHelper::CreateRectangularStaticBody(phyWorld, 300, 10);//techo
    upBody->SetTransform(b2Vec2(150.0f, 300.0f), 0.0f);

    leftWallBody = Box2DHelper::CreateRectangularStaticBody(phyWorld, 10, 300);//pared izquierda
    leftWallBody->SetTransform(b2Vec2(0.0f, 150.0f), 0.0f);

    rightWallBody = Box2DHelper::CreateRectangularStaticBody(phyWorld, 10, 300);//pared derecha
    rightWallBody->SetTransform(b2Vec2(300.0f, 150.0f), 0.0f);

    revolute_head.Initialize(firstBody, secondBody, b2Vec2(10.0f +50, 74.0f - 25));
    revolute_head.upperAngle = (0.4);
    revolute_head.lowerAngle = (0.1);
    revolute_head.collideConnected = true;
    b2RevoluteJoint* revoluteHead = (b2RevoluteJoint*)phyWorld->CreateJoint(&revolute_head);

    revolute_armR.Initialize(firstBody, thirdBody, b2Vec2(9.0f + 50, 74.0f - 25));
    revolute_armR.upperAngle = (0.1);
    revolute_armR.lowerAngle = (0.3);
    revolute_armR.collideConnected = true;
    b2RevoluteJoint* revoluteArmR = (b2RevoluteJoint*)phyWorld->CreateJoint(&revolute_armR);

    revolute_armL.Initialize(firstBody, fourthBody, b2Vec2(11.0f + 50, 74.0f - 25));
    revolute_armL.upperAngle = (0.1);
    revolute_armL.lowerAngle = (0.3);
    revolute_armL.collideConnected = true;
    b2RevoluteJoint* revoluteArmL = (b2RevoluteJoint*)phyWorld->CreateJoint(&revolute_armL);

    revolute_legR.Initialize(firstBody, fifthBody, b2Vec2(9.25f + 50, 76.0f - 25));
    revolute_legR.upperAngle = (0.1);
    revolute_legR.lowerAngle = (0.15);
    revolute_legR.collideConnected = true;
    b2RevoluteJoint* revoluteLegR = (b2RevoluteJoint*)phyWorld->CreateJoint(&revolute_legR);

    revolute_legL.Initialize(firstBody, sixthBody, b2Vec2(10.75f + 50, 76.0f -25));
    revolute_legL.upperAngle = (0.1);
    revolute_legL.lowerAngle = (0.15);
    revolute_legL.collideConnected = true;
    b2RevoluteJoint* revoluteLegL = (b2RevoluteJoint*)phyWorld->CreateJoint(&revolute_legL);

    setInfo(naveBody, 0);//llamo a la funcion setInfo y le paso el body al que le quiero asignar UserData y el indice
    setInfo(rocaBody, 1);//ya que el UserData -en este caso- es un struct que he crado y esta compuesto por;
    setInfo(firstObstacleBody, 2);// un int que representa el tipo de objeto(plataforma = 2, player = 0, proyectil = 1, etc..)
    setInfo(secondObstacleBody, 2);//y un puntero al body
    setInfo(thirdObstacleBody, 2);
    setInfo(fourthObstacleBody, 2);
    setInfo(fifthObstacleBody, 2);
    setInfo(groundBody, 2);
    setInfo(upBody, 2);
    setInfo(leftWallBody, 2);
    setInfo(rightWallBody, 2);
    setInfo(firstBody, 3);
    setInfo(secondBody, 3);
    setInfo(thirdBody, 3);
    setInfo(fourthBody, 3);
    setInfo(fifthBody, 3);
    setInfo(sixthBody, 3);
    
    
}
void NivelUno::unload(b2World* phyWorld) {//DESTRUYE CADA ELEMENTO DEL NIVEL<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<
    if (firstObstacleBody) {
        phyWorld->DestroyBody(firstObstacleBody);
        firstObstacleBody = nullptr;//para evitar borrar demas
    }
    if (secondObstacleBody) {
        phyWorld->DestroyBody(secondObstacleBody);
        secondObstacleBody = nullptr;//para evitar borrar demas
    }
    if (thirdObstacleBody) {
        phyWorld->DestroyBody(thirdObstacleBody);
        thirdObstacleBody = nullptr;//para evitar borrar demas
    }
    if (fourthObstacleBody) {
        phyWorld->DestroyBody(fourthObstacleBody);
        fourthObstacleBody = nullptr;//para evitar borrar demas
    }
    if (fifthObstacleBody) {
        phyWorld->DestroyBody(fifthObstacleBody);
        fifthObstacleBody = nullptr;//para evitar borrar demas
    }
    if (naveBody) {
        phyWorld->DestroyBody(naveBody);
        naveBody = nullptr;
    }
    if (rocaBody) {
        phyWorld->DestroyBody(rocaBody);
        rocaBody = nullptr;
    }
    if (firstBody) {
        phyWorld->DestroyBody(firstBody);
        firstBody = nullptr;
    }
    if (secondBody) {
        phyWorld->DestroyBody(secondBody);
        secondBody = nullptr;
    }
    if (thirdBody) {
        phyWorld->DestroyBody(thirdBody);
        thirdBody = nullptr;
    }
    if (fourthBody) {
        phyWorld->DestroyBody(fourthBody);
        fourthBody = nullptr;
    }
    if (fifthBody) {
        phyWorld->DestroyBody(fifthBody);
        fifthBody = nullptr;
    }
    if (sixthBody) {
        phyWorld->DestroyBody(sixthBody);
        sixthBody = nullptr;
    }
}
void Niveles::setInfo(b2Body* _body, int _tipo) {//funcion para asignarle UserData a los Fixtures(formas) de los bodis
    BodyInfo* info = new BodyInfo();//creo un nuevo BodyInfo(struct)
    info->tipo = _tipo;//al tipo la paso un int que representa el tipo de objeto que es, por ejemplo, a todas las plataformas les paso 2, al helicoptero le paso 0, al todos los bodis del esqueleto le paso 3
    info ->body = _body;//le paso el body al que le quiero asignar un userData
    //como algunos bodis creados por box2dHelper tienen mas de un fixture es necesario asignarle a todos los fixtures del body
    for (b2Fixture* f = _body->GetFixtureList(); f; f = f->GetNext()) {//recorre todos los fixtures del body que le pase y le asigna el user data
        f->GetUserData().pointer = reinterpret_cast<uintptr_t>(info);
    }
}