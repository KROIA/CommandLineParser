#pragma once
#include "CommandLineParser_base.h"
#include <string>
#include <vector>
#include <utility>

namespace CommandLineParser
{
	class COMMAND_LINE_PARSER_API Argument
	{
		public:
		Argument();
		Argument(const std::vector<std::string>& names, const std::string& value);
		Argument(const std::string& name, const std::string& value);
		Argument(const std::vector<std::string>& names, const std::vector<std::string>& value);
		Argument(const std::string& name, const std::vector<std::string>& value);
		Argument(const std::string& name);
		Argument(const std::vector<std::string>& names);
		
		Argument(const Argument& other);
		Argument& operator=(const Argument& other);
		
		~Argument();

		size_t getValueCount() const { return m_values.size(); }
		size_t getNameCount() const { return m_names.size(); }

		// Ref-qualified: calls on a temporary (e.g. list.getArgument("x").getValues())
		// return by value so range-for over the result cannot dangle.
		const std::vector<std::string>& getNames() const& { return m_names; }
		std::vector<std::string> getNames() && { return std::move(m_names); }
		// Out-of-range index returns an empty string.
		const std::string& getName(size_t index = 0) const&
		{
			static const std::string empty;
			return index < m_names.size() ? m_names[index] : empty;
		}
		std::string getName(size_t index = 0) && { return index < m_names.size() ? std::move(m_names[index]) : std::string(); }
		const std::string& getValue(size_t index = 0) const&
		{
			static const std::string empty;
			return index < m_values.size() ? m_values[index] : empty;
		}
		std::string getValue(size_t index = 0) && { return index < m_values.size() ? std::move(m_values[index]) : std::string(); }
		const std::vector<std::string>& getValues() const& { return m_values; }
		std::vector<std::string> getValues() && { return std::move(m_values); }


		bool hasName(const std::string& name) const;
		bool hasAnyName(const std::vector<std::string>& names) const;

		void setValue(const std::string& value) { m_values = { value }; }
		void setValues(const std::vector<std::string>& values) { m_values = values; }
		void clearValues() { m_values.clear(); }
		void addValue(const std::string& value) { m_values.push_back(value); }


		static void setArgumentPrefix(const std::string& prefix){ s_argumentPrefix = prefix; }
		static const std::string& getArgumentPrefix() { return s_argumentPrefix; }

		static void setArgumentAssignment(const std::string& assignment) { s_argumentAssignment = assignment; }
		static const std::string& getArgumentAssignment() { return s_argumentAssignment; }

		static void setValueListSeparator(const std::string& separator) { s_valueListSeparator = separator; }
		static const std::string& getValueListSeparator() { return s_valueListSeparator; }

		static bool parse(Argument& out, const std::string& command);
		
		

		private:
		std::vector<std::string> m_names;
		std::vector<std::string> m_values;

		static std::string s_argumentPrefix;
		static std::string s_argumentAssignment;
		static std::string s_valueListSeparator;
	};
}