#pragma once

#include <string>
#include <vector>

namespace deanery
{

// Рабочая программа курса. Вложенный объект: курс владеет им единолично.
class Syllabus
{
private:
    std::vector<std::string> m_topics{};

public:
    void AddTopic(const std::string& topic) { m_topics.push_back(topic); }
    [[nodiscard]] std::size_t GetTopicCount() const { return m_topics.size(); }
    [[nodiscard]] const std::string& GetTopic(std::size_t index) const { return m_topics.at(index); }
    void SetTopic(std::size_t index, const std::string& topic) { m_topics.at(index) = topic; }
};

} // namespace deanery
