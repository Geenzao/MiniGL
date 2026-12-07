#include "MiniGL/App.h"

class AppSimple : public mgl::App
{
public:
    AppSimple(int width, int height) : App(width, height, 4, 6) {};

protected:
    static constexpr float FLOOR_Y = -2.f;          // hauteur du sol (sous le sac à dos)
    static constexpr float FLOOR_HALF_SIZE = 10.f;

    void Init() override
    {
        // initialize what needs to be rendered here
        // camera
        m_camera = std::make_unique<mgl::Camera>(glm::vec3(0, 0, 0), m_window.AspectRatio(), 70.f, .01f, 1000.f);

        // simple shader
        s.AddShaderFromFile(mgl::gpu::Shader::ShaderSource(mgl::gpu::Shader::Vertex, "shaders/default.vert"));
        s.AddShaderFromFile(mgl::gpu::Shader::ShaderSource(mgl::gpu::Shader::Fragment, "shaders/default.frag"));
        s.Create();

        // meshes to draw : le sac à dos (texturé) et un plan en dessous (couleur unie)
        m_meshes.push_back(std::move(mgl::Mesh("resources/models/backpack.obj")));
        m_models.push_back(glm::mat4(1.f));
        m_useTexture.push_back(1);
        m_colors.push_back(glm::vec3(.8f));

        m_meshes.push_back(mgl::Mesh::GeneratePlane(FLOOR_HALF_SIZE));
        m_models.push_back(glm::translate(glm::mat4(1.f), glm::vec3(0.f, FLOOR_Y, 0.f)));
        m_useTexture.push_back(0);
        m_colors.push_back(glm::vec3(.6f, .6f, .65f));

        t = std::make_unique<mgl::gpu::Texture>(mgl::gpu::Texture::TextureTarget::Target2D, "resources/models/diffuse.jpg", true);

        mgl::gpu::GLUtils::ClearColor({.2f, .2f, .2f, 1.f});
        mgl::gpu::GLUtils::SetDepthTesting(true);
        mgl::gpu::GLUtils::SetViewportSize(m_window.Width(), m_window.Height());
    }

    void Render() override
    {
        m_gpuDeltaTime.Begin();
        // clear the framebuffer
        mgl::gpu::GLUtils::Clear();

        s.Bind();
        s.UniformData("viewMatrix", m_camera->View());
        s.UniformData("projectionMatrix", m_camera->Projection());
        t->Bind(0);
        s.UniformData("albedo", 0);

        for (size_t i = 0; i < m_meshes.size(); i++)
        {
            s.UniformData("modelMatrix", m_models[i]);
            s.UniformData("useTexture", m_useTexture[i]);
            s.UniformData("baseColor", m_colors[i]);
            m_meshes[i].Draw();
        }

        m_gpuDeltaTime.End();
    }

private:
    mgl::gpu::Shader s;
    std::unique_ptr<mgl::gpu::Texture> t;
    std::vector<glm::mat4> m_models;
    std::vector<glm::vec3> m_colors;
    std::vector<int> m_useTexture;
};
