#include "OpenGLObject.h"

namespace engine::graphics
{
	OpenGLObject::OpenGLObject()
	{
	}

	OpenGLObject::~OpenGLObject()
	{
		m_nObjectID = INVALID_OBJECT_ID;
	}

	unsigned int OpenGLObject::GetObjectID() const
	{
		return m_nObjectID;
	}
}
