#pragma once

#include "../Common.h"
#include "IAction.h"
#include "ActionCategory.h"
#include <unordered_map>
#include <vector>
#include <typeinfo>

namespace common::actions
{
	template<class TContext>
	class ActionQueue final : public NonCopyableObject
	{
	private:
		using Action = Scope<IAction<TContext>>;

	public:
		ActionQueue()
		{
		}

		~ActionQueue()
		{
		}

	public:
		bool Enqueue(IN Action oAction)
		{
			if (!oAction)
				return false;

			auto& oActionQueue = m_oActionQueues[oAction->GetCategory()];

			if(oActionQueue.size() >= MAX_QUEUED_ACTIONS)
			{
				LOG_WARN(COMMON_LOG_ACTION_QUEUE_FULL, typeid(*oAction).name(), MAX_QUEUED_ACTIONS);
				return false;
			}

			oActionQueue.push_back(std::move(oAction));

			return true;
		}

		void Execute(IN TContext& oContext, const IN ActionCategory eActionCategory)
		{
			auto& oActionQueue = m_oActionQueues[eActionCategory];
			for (auto& oAction : oActionQueue)
			{
				if (oAction->Execute(oContext))
					continue;

				oAction->OnFailure(oContext);
				LOG_WARN(COMMON_LOG_ACTION_FAILED, typeid(oAction->get()).name());
			}

			oActionQueue.clear();
		}

	private:
		std::unordered_map<ActionCategory, std::vector<Action>> m_oActionQueues;
	};
}