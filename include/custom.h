#ifndef CUSTOM_H
#define CUSTOM_H

#include <stdbool.h>
#include <rule.h>

// asks the user simple questions and fills the rule with the answers
// returns true if the resulting rule is valid
bool customRuleQuestionnaire(Rule *r);

#endif
