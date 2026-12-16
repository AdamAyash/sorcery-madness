#pragma once

#include "../Common.h"
#include "ActionCategory.h"

namespace common::actions
{
	template<class TContext>
	class IAction
	{
	protected:
		IAction()
		{
		}

	public:
		virtual ~IAction()
		{
		}

	public:
		virtual bool Execute(TContext& oContext) PURE;
		virtual bool OnFailure(TContext& oContext) PURE;

		virtual ActionCategory GetCategory() const PURE;
	};
}

#define ACTION_CATEGORY(category)                                                     \
    static common::actions::ActionCategory GetStaticCategory() { return common::actions::ActionCategory::category; } \
    common::actions::ActionCategory GetCategory() const override { return GetStaticCategory(); }

