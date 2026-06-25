class Renderer
{
public:
    Renderer();
    void Draw();
private:
    unsigned int VAO{};
    unsigned int VBO{};
    unsigned int shaderProgram{};
};
