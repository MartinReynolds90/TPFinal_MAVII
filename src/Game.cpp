#include "Game.h"



// Constructor de la clase Game
Game::Game(int ancho, int alto, std::string titulo)
{
    // Inicialización de la ventana de renderizado
    alto = 1000;
    ancho = 1900;
    wnd = new RenderWindow(VideoMode(ancho, alto), titulo);
    wnd->setVisible(true);
    fps = 60;
    wnd->setFramerateLimit(fps);
    srand(time(NULL));


    frameTime = 1.0f / fps;
   // SetZoom(); // Configuración del zoom de la cámara
    InitPhysics(); // Inicialización del mundo físico
    impulso.x = 0;
    impulso.y = 0;
    impulsoSalto.y = -5 ;
    impulsoSalto.x = 0;
    Vector2i coordenadas_mouse;
    direccionX = 0;
    direccionY = 0;
    distanciaX = 0;
    distanciaY = 0;

    indiceNivel = 1;

    for (int i = 0; i < 5; i++) {//inicio el arreglo de teclas como no presionadas
        teclas[i] = false;
    }
    fuerzaNave.x = 0;
    fuerzaNave.y = 0;

    music = new Music;
    music->openFromFile("musica.WAV");
    music->play();
    music->setVolume(70);


    //buffer = new SoundBuffer;
    //buffer->loadFromFile("retro-coin.WAV");
    //sound = new Sound;
    //sound->setBuffer(*buffer);


    buffer_propeller = new SoundBuffer;
    buffer_propeller->loadFromFile("propulsor3.WAV");
    sound_propeller = new Sound;
    sound_propeller->setBuffer(*buffer_propeller);
   
}
Game::~Game() {
    delete wnd;
    delete phyWorld;
    delete debugRender;
    delete nivelActual;
    delete helicopteroAvatar;
    delete avatarPlataformaUno;
    delete avatarPiernaDerecha;
    delete avatarPiernaIzquierda;
    delete avatarBrazoDerecho;
    delete avatarBrazoIzquierdo;
    delete avatarTorso;
    delete avatarPiedra;
    delete avatarCabeza;
    delete avatarHuevo;

}
// Método principal que maneja el bucle del juego
void Game::Loop()
{
    while (wnd->isOpen())
    {
        music->setLoop(true);
        camara.setSize(200.0f, 200.0f);//escala de la camara
        camara.setCenter(nivelActual->naveBody->GetPosition().x  , nivelActual->naveBody->GetPosition().y );// Centra la vista en estas coordenadas
        wnd->setView(camara);


        wnd->clear(clearColor); // Limpia la ventana con un color especificado
        if (nivelActual->rocaBody->IsAwake() == false) {//si quedo quieta
            impulso.x = 0;
            impulso.y = 0;
        }
        DoEvents(); // Procesa los eventos del sistema
        UpdatePhysics(); // Actualiza la simulación física
        DrawGame(); // Dibuja el juego en la ventana
        wnd->display(); // Muestra la ventana renderizada

        
    }
}


// Actualiza la simulación física
void Game::UpdatePhysics()
{
    phyWorld->Step(frameTime, 8, 8); // Avanza la simulación física
    phyWorld->ClearForces(); // Limpia las fuerzas aplicadas a los cuerpos
    phyWorld->DebugDraw(); // Dibuja el mundo físico (para depuración)//DESACTIVAR POARA SOLO VER LOS SPRITES Y NO LOS BODY DEL MUNDO FISICO<<<<<<<<<<<<<<<
    if (nivelActual->isCompleted()) {
        indiceNivel++;
        cargarSiguienteNivel();
    }
    if (teclas[4] == true) {
        nivelActual->naveBody->ApplyForceToCenter(b2Vec2(fuerzaNave.x, fuerzaNave.y), true);
        helicopteroAvatar->animation(0, 264, 128, 128, 3);
    }
    if (teclas[3] == true) {
        nivelActual->naveBody->ApplyForceToCenter(b2Vec2(fuerzaNave.x, fuerzaNave.y), true);
        helicopteroAvatar->animation(0, 128, 128, 128, 3);
    }
    if (teclas[2] == true) {
        nivelActual->naveBody->ApplyForceToCenter(b2Vec2(fuerzaNave.x, fuerzaNave.y), true);
        helicopteroAvatar->animation(0, 0, 128, 128, 3);
    }
    if (teclas[1] == true) {
        nivelActual->naveBody->ApplyForceToCenter(b2Vec2(fuerzaNave.x, fuerzaNave.y), true);
        helicopteroAvatar->animation(0, 0, 128, 128, 3);
    }
    else {//si no hay ninguna tecla presionada 
        helicopteroAvatar->animation(0, 0, 128, 128, 3);
    }

}

// Dibuja los elementos del juego en la ventana
void Game::DrawGame()
{

    helicopteroAvatar->Actualizar();//Sprite del helicoptero
    helicopteroAvatar->Dibujar(*wnd);
    avatarPlataformaUno->Actualizar();
    avatarPlataformaUno->Dibujar(*wnd);
    avatarPiernaIzquierda->Actualizar();
    avatarPiernaDerecha->Actualizar();
    avatarPiernaIzquierda->Dibujar(*wnd);
    avatarPiernaDerecha->Dibujar(*wnd);
    avatarBrazoIzquierdo->Actualizar();
    avatarBrazoDerecho->Actualizar();
    avatarBrazoIzquierdo->Dibujar(*wnd);
    avatarBrazoDerecho->Dibujar(*wnd);
    avatarTorso->Actualizar();
    avatarTorso->Dibujar(*wnd);
    avatarPiedra->Actualizar();
    avatarPiedra->Dibujar(*wnd);
    avatarCabeza->Actualizar();
    avatarCabeza->Dibujar(*wnd);
    avatarHuevo->Actualizar();
    avatarHuevo->Dibujar(*wnd);
}

// Procesa los eventos del sistema
void Game::DoEvents()
{
    Event evt;
    while (wnd->pollEvent(evt))
    {
        if (Event::Closed) {
            wnd->close(); // Cierra la ventana
        }
        if (evt.type == Event::KeyPressed) {
            if (evt.key.code == Keyboard::N) {
                indiceNivel++;
                cargarSiguienteNivel();
            }
            if (evt.key.code == Keyboard::Escape) {
                wnd->close();
            }
            if (evt.key.code == Keyboard::A) {
                teclas[4] = true;
                fuerzaNave.x = -100;
            }
            if (evt.key.code == Keyboard::D) {
                teclas[3] = true;
                fuerzaNave.x = 100;
            }
            if (evt.key.code == Keyboard::W) {
                teclas[1] = true;
                fuerzaNave.y = -300;
            }
            if (evt.key.code == Keyboard::S) {
                teclas[2] = true;
                fuerzaNave.y = 100;
            }
            if (evt.key.code == Keyboard::E) {//cuando presiona E engancha el objeto y pone como base del resorte la posicion del la nave
                if (resorte_r == nullptr) {
                    resorte.Initialize(nivelActual->naveBody, nivelActual->thirdObstacleBody, b2Vec2(nivelActual->naveBody->GetPosition().x, nivelActual->naveBody->GetPosition().y));
                    resorte.upperAngle = (0.1);
                    resorte.lowerAngle = (0.15);
                    resorte.collideConnected = true;
                    resorte_r = (b2RevoluteJoint*)phyWorld->CreateJoint(&resorte);//aca recioen creo el resorte ("resorte_r") con las caracteristicas que prepare en la plantilla(struct)"resorte"
                }
            }
            if (evt.key.code == Keyboard::R) {
                if (resorte_r != nullptr) {
                    phyWorld->DestroyJoint(resorte_r);
                    resorte_r = nullptr;
                }
            }
           /* if (evt.key.code == Keyboard::C) {
                nivelActual->rocaBody->SetTransform(b2Vec2(nivelActual->secondBody->GetPosition().x, nivelActual->secondBody->GetPosition().y - 5),0.0);
            }*/
           
        }
        if (evt.type == Event::KeyReleased) {
            if (evt.key.code == Keyboard::A) {
                teclas[4] = false;
                fuerzaNave.x = 0;
            }
            if (evt.key.code == Keyboard::D) {
                teclas[3] = false;
                fuerzaNave.x = 0;
            }
            if (evt.key.code == Keyboard::W) {
                teclas[1] = false;
                fuerzaNave.y = 0;
            }
            if (evt.key.code == Keyboard::S) {
                teclas[2] = false;
                fuerzaNave.y = 0;
            }
            if (evt.key.code == Keyboard::E) {
                teclas[5] = false;
            }
        }
        if(evt.type == Event::MouseButtonPressed){ //si se presiona un boton del mouse
            Vector2f posClic = wnd->mapPixelToCoords(Vector2i(evt.mouseButton.x, evt.mouseButton.y));
            //rocaBody->SetTransform(b2Vec2(firstBody->GetPosition().x, firstBody->GetPosition().y - 3), 0.0f);//antes de calcular la direccion se posiciona justo encima del player
           
           /* if (posClic.y <= nivelActual->rocaBody->GetPosition().y) {
                direccionY = -1;
                distanciaY = nivelActual->rocaBody->GetPosition().y - posClic.y;
            }
            else {
                direccionY = 1;
                distanciaY = posClic.y - nivelActual->rocaBody->GetPosition().y;
            }
            if (posClic.x <= nivelActual->rocaBody->GetPosition().x) {
                direccionX = -1;
                distanciaX = nivelActual->rocaBody->GetPosition().x - posClic.x;
            }
            else {
                direccionX = -1;
                distanciaX = nivelActual->rocaBody->GetPosition().x - posClic.x;
            }*/
            ///LANZAMIENTO DEL GIGANTE>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>
            if (nivelActual->firstBody->GetPosition().y <= nivelActual->naveBody->GetPosition().y) {
                direccionY = 1;
                distanciaY =nivelActual->naveBody->GetPosition().y  - nivelActual->firstBody->GetPosition().y;
            }
            else {
                direccionY = -1;
                distanciaY =nivelActual->firstBody->GetPosition().y - nivelActual->naveBody->GetPosition().y;
            }
            if (nivelActual->firstBody->GetPosition().x <= nivelActual->naveBody->GetPosition().x) {
                direccionX = 1;
                distanciaX =nivelActual->naveBody->GetPosition().x - nivelActual->firstBody->GetPosition().x ;
            }
            else {
                direccionX = -1;
                distanciaX =nivelActual->firstBody->GetPosition().x - nivelActual->naveBody->GetPosition().x ;
            }

            impulso.x = distanciaX * 10 * (direccionX);
            impulso.y = distanciaY * 10 * (direccionY);

      
            //firstBody->ApplyLinearImpulseToCenter(impulso, true);//
            nivelActual->rocaBody->SetTransform(b2Vec2(nivelActual->secondBody->GetPosition().x, nivelActual->secondBody->GetPosition().y - 5), 0.0);
            nivelActual->rocaBody->ApplyLinearImpulseToCenter(impulso, true);
         
        }
    }

    nivelActual->naveBody->SetAwake(true); // Activa el cuerpo para que responda a fuerzas y colisiones

   
}



// Inicializa el mundo físico y los elementos estáticos del juego
void Game::InitPhysics()
{
    // Inicializa el mundo físico con la gravedad por defecto
    phyWorld = new b2World(b2Vec2(0.0f, 9.8f));
    phyWorld->SetContactListener(&contactListener);//INICIO EL LISTENER(PARA LAS COLISIONES)
    // Inicializa el renderizador de depuración para el mundo físico
    debugRender = new SFMLRenderer(wnd);
    debugRender->SetFlags(UINT_MAX); // Configura el renderizado para que muestre todo
    phyWorld->SetDebugDraw(debugRender); 

    nivelActual = new NivelUno();
    nivelActual->load(phyWorld);
    
    texturaHelicoptero.loadFromFile("Assets/helicoptero128.png");
    texturaPlataformaUno.loadFromFile("Assets/plataforma1.png");
    texturaPierna.loadFromFile("Assets/pierna1.png");
    texturaBrazoD.loadFromFile("Assets/brazo1.png");
    texturaBrazoI.loadFromFile("Assets/brazo2.png");
    texturaTorso.loadFromFile("Assets/torso1.png");
    texturaPiedra.loadFromFile("Assets/piedra11.png");
    texturaCabeza.loadFromFile("Assets/cabeza.png");
    texturaHuevo.loadFromFile("Assets/pelota.png");
    helicopteroAvatar = new Avatar(nivelActual->naveBody, new sf::Sprite(texturaHelicoptero));
    avatarPlataformaUno = new Avatar(nivelActual->firstObstacleBody, new sf::Sprite(texturaPlataformaUno));
    avatarPiernaDerecha = new Avatar(nivelActual->fifthBody, new sf::Sprite(texturaPierna));
    avatarPiernaIzquierda = new Avatar(nivelActual->sixthBody, new sf::Sprite(texturaPierna));
    avatarBrazoDerecho = new Avatar(nivelActual->thirdBody, new sf::Sprite(texturaBrazoD));
    avatarBrazoIzquierdo = new Avatar(nivelActual->fourthBody, new sf::Sprite(texturaBrazoI));
    avatarTorso = new Avatar(nivelActual->firstBody, new sf::Sprite(texturaTorso));
    avatarPiedra = new Avatar(nivelActual->rocaBody, new sf::Sprite(texturaPiedra));
    avatarCabeza = new Avatar(nivelActual->secondBody, new sf::Sprite(texturaCabeza));
    avatarHuevo = new Avatar(nivelActual->thirdObstacleBody, new sf::Sprite(texturaHuevo));
}

void Game::cambiarNivel(Niveles* nuevoNivel) {
    if (nivelActual != nullptr) {
        nivelActual->unload(phyWorld);
        delete nivelActual;
    }
    if (resorte_r != nullptr) {//destruyte el resorte del heliucoptero antes de cambiar de nivel
        phyWorld->DestroyJoint(resorte_r);
        resorte_r = nullptr;
    }
    nivelActual = nuevoNivel;
    nivelActual->load(phyWorld);
}

void Game::cargarSiguienteNivel() {
    switch (indiceNivel) {
    case 1:
        cambiarNivel(new NivelUno());
        break;
    case 2:
        cambiarNivel(new NivelDos());
        break;
    case 3:
        cambiarNivel(new NivelTres());
        break;
    }
}

