#include "app.h"
#include "renderer.h"

namespace Tmpl8 {

Application* CreateApplication()
{
	return new Renderer();
}

} // namespace Tmpl8
