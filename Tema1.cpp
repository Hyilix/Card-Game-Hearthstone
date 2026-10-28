#include "Tema1.h"
#include "utils/gl_utils.h"

Tema1::Tema1() {
    gameplay_handler = new GameplayHandler();
}

Tema1::~Tema1() {
    delete gameplay_handler;
}

void Tema1::Init() {
    // TODO: Implement your own camera
    glm::ivec2 resolution = window->GetResolution();
    auto camera = GetSceneCamera();
    camera->SetOrthographic(0, (float)resolution.x, 0, (float)resolution.y, 0.01f, 400);
    camera->SetPosition(glm::vec3(0, 0, 50));
    camera->SetRotation(glm::vec3(0, 0, 0));
    camera->Update();
    GetCameraInput()->SetActive(false);

    // Init the shapes
    Mesh *trig_fill = object2D::CreateTriangle("trig_fill", 
            { glm::vec3(0, 0, 0), glm::vec3(100, 0, 0), glm::vec3(0, 100, 0)},
            { Color(255, 0, 0), Color(0, 255, 0), Color(0, 0, 255)},
            false);
    AddMeshToList(trig_fill);

    Mesh *square = object2D::CreateSquare(
            "square",
            glm::vec3(500, 500, 0),
            50,
            Color(255, 255, 0),
            true);
    AddMeshToList(square);
}

void Tema1::FrameStart() {
    // Clear screen
    glClearColor(0, 0, 0, 1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // TODO: Move this from framestart to other functions?
    // Set viewport
    glm::ivec2 resolution = window->GetResolution();
    glViewport(0, 0, resolution.x, resolution.y);
}

void Tema1::Update(float deltaTimeSeconds) {
    gameplay_handler->update(deltaTimeSeconds);

    glm::mat3 modelMatrix = glm::mat3(1);
    // modelMatrix *= transform2D::Translate(100, 100);

    RenderMesh2D(meshes["square"], shaders["VertexColor"], modelMatrix);
}

void Tema1::FrameEnd() {

}

void Tema1::OnInputUpdate(float deltaTime, int mods) {

}

void Tema1::OnKeyPress(int key, int mods) {

}

void Tema1::OnKeyRelease(int key, int mods) {

}

void Tema1::OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY) {

}

void Tema1::OnMouseBtnPress(int mouseX, int mouseY, int button, int mods) {

}

void Tema1::OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods) {

}

void Tema1::OnMouseScroll(int mouseX, int mouseY, int offsetX, int offsetY) {

}

void Tema1::OnWindowResize(int width, int height) {

}
