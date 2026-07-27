#pragma once

#include "pch.h"

namespace Dark {

	template <typename T>
	class ThreadSafeQueue
	{

	private:
		std::queue<T> m_Queue;
		std::mutex m_MutexKey;

	public:
		ThreadSafeQueue() = default;
		~ThreadSafeQueue() = default;

		void Push(T value) {
			std::lock_guard<std::mutex> keyLock{ m_MutexKey };
			m_Queue.push(std::move(value));
		}

		bool Pop(T& outValue) {
			std::lock_guard<std::mutex> keyLock{ m_MutexKey };
			if (m_Queue.empty()) {
				return false;
			}

			outValue = std::move(m_Queue.front());
			m_Queue.pop();
			return true;
		}

		bool IsEmpty() {
			std::lock_guard<std::mutex> keyLock{ m_MutexKey };
			return m_Queue.empty();
		}
	};

}