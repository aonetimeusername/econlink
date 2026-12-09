#include "tasks.h"
#include <stdio.h>
#include <string.h>

#define OPTION "Type the option; F4 skip if it is in a table"
#define MARKS "e.g. 6; F4 skip"
const task_info tasks[T_COUNT] = {
 [T_MCQ]={"Multiple choice (A-D)",5,{"Question","Option A","Option B","Option C","Option D"},{"Stem; describe any table/diagram in words",OPTION,OPTION,OPTION,OPTION},30,false},
 [T_LONG]={"Long answer (marks)",3,{"Question","Marks (optional)","Case / data (optional)"},{"Whole question with its command word",MARKS,"e.g. Norland, unemployment 6.8% to 5.9%"},6,false},
 [T_DEFINE]={"Define a term",1,{"Term"},{"e.g. inflation, fiscal policy, HDI"},0,false},
 [T_COMPARE]={"Compare / differences",3,{"First","Second","Feature (optional)"},{"e.g. fiscal policy, absolute poverty","e.g. monetary policy, relative poverty","e.g. speed, cost; else F4"},4,false},
 [T_DISCUSS]={"Discuss / evaluate (6-8 marks)",3,{"Question","Case country / figures (opt)","Marks (optional)"},{"e.g. whether a tax cut will reduce poverty","e.g. Norland, inflation 2.1% to 4.5%","e.g. 8 or 6; F4 skip"},6,false},
 [T_POLICY]={"Effect of a policy",3,{"Policy","Effect on (optional)","Case / figures (optional)"},{"e.g. cut interest rates, raise income tax","e.g. inflation, unemployment; else F4","e.g. Norland, recession, 7% unemployment"},6,false},
 [T_CONFLICT]={"Conflict between two aims",2,{"First aim","Second aim"},{"e.g. economic growth, low unemployment","e.g. stable prices, balance of payments"},0,false},
 [T_CAUSES]={"Causes / consequences",3,{"Issue","Causes or consequences (opt)","Context (optional)"},{"e.g. inflation, unemployment, poverty","e.g. consequences; else F4 both","e.g. for savers, developing country"},6,false},
 [T_MEASURE]={"How is it measured?",1,{"Indicator"},{"e.g. CPI, unemployment, GDP, HDI, poverty"},0,false},
 [T_DATA]={"Data / extract question",3,{"Data or extract","Question","Marks (optional)"},{"Key figures and facts from the extract","What it asks; command word",MARKS},4,false},
 [T_CALC]={"Calculation",3,{"Calculate","Values","Units (optional)"},{"e.g. inflation rate, % change, real GDP","e.g. CPI 125 to 130","e.g. %, $ million; else F4"},4,false},
 [T_DIAGRAM]={"Diagram in words",2,{"Diagram","Change shown (optional)"},{"e.g. PPC, demand and supply","e.g. economic growth, more investment"},2,false},
};

bool task_number_valid(const char *value) { return value && value[0]; }

static const char *given(const char *value,const char *fallback) { return value[0]?value:fallback; }

bool task_prompt(task_id id,const char v[][TASK_VALUE],char *out,size_t size) {
    if(id<0||id>=T_COUNT||size<2)return false;
    out[0]=0;
    switch(id){
    case T_MCQ:
        if(v[1][0]||v[2][0]||v[3][0]||v[4][0])
            snprintf(out,size,"Multiple-choice question, one correct answer: %s A) %s B) %s C) %s D) %s. Give ANSWER: <letter> first, then why it is correct and why each other option is wrong.",v[0],given(v[1],"(not typed)"),given(v[2],"(not typed)"),given(v[3],"(not typed)"),given(v[4],"(not typed)"));
        else
            snprintf(out,size,"Multiple-choice question, one correct answer: %s (The options A-D are in a table or diagram that I cannot type.) Give the correct answer in words and how to recognise the right option.",v[0]);
        break;
    case T_LONG:snprintf(out,size,"Exam question%s%s%s: %s%s%s Answer to earn every mark: the command word decides the layers (Define L1; Explain L1+L3 twice; Analyse L1+L2+L3; Discuss all four on both sides + conclusion). L2 = the case and its figures compared; L3 = because-therefore-consequently chain; L4 = however / it depends on.",v[1][0]?" (":"",v[1],v[1][0]?" marks)":"",v[0],v[2][0]?" Extract/data: ":"",v[2]);break;
    case T_DEFINE:snprintf(out,size,"Define %s in exact mark-scheme wording (2 marks), then give one example.",v[0]);break;
    case T_COMPARE:snprintf(out,size,"Compare %s and %s%s%s. Give paired statements for each difference (%s ... ; %s ...), then any similarity.",v[0],v[1],v[2][0]?" in terms of ":"",v[2],v[0],v[1]);break;
    case T_DISCUSS:snprintf(out,size,"Discuss %s%s%s (%s marks). Use all four layers on BOTH sides: for (L1 fact, L2 the case and its figures compared, L3 because-therefore-consequently chain) and against (L4 however: spare capacity, short vs long term, cause of the problem), then a conclusion starting Overall that says what it depends on.",v[0],v[1][0]?". Case: ":"",v[1],given(v[2],"8"));break;
    case T_POLICY:snprintf(out,size,"Analyse the effect of this policy: %s, on %s%s%s. Give the chain of reasoning (policy -> mechanism -> aggregate demand or costs -> outcome) written with because / therefore / consequently, use the case and its figures if given, then the limitations (however / it depends on: spare capacity, time lags, short vs long term) and side effects on other aims.",v[0],given(v[1],"the main macroeconomic aims"),v[2][0]?". Case: ":"",v[2]);break;
    case T_CONFLICT:snprintf(out,size,"Explain why there may be a conflict between the aims of %s and %s. Give the chain of reasoning, a policy example, and when the conflict may not happen.",v[0],v[1]);break;
    case T_CAUSES:snprintf(out,size,"Explain the %s of %s%s%s. Develop each point with a chain of reasoning and name who is affected.",given(v[1],"causes and consequences"),v[0],v[2][0]?". Context: ":"",v[2]);break;
    case T_MEASURE:snprintf(out,size,"Explain how %s is measured, step by step, with the formula if there is one, and give its limitations.",v[0]);break;
    case T_DATA:snprintf(out,size,"Extract/data: %s. Question%s%s%s: %s. Use the data: compare its figures with units (e.g. fell from 6.8%% to 5.9%%), then apply economic reasoning with because / therefore / consequently.",v[0],v[2][0]?" (":"",v[2],v[2][0]?" marks)":"",v[1]);break;
    case T_CALC:snprintf(out,size,"Calculate the %s from: %s%s%s. Show the formula, the substitution and the answer with units; round to 2 decimal places unless told otherwise.",v[0],v[1],v[2][0]?". Units: ":"",v[2]);break;
    case T_DIAGRAM:snprintf(out,size,"Describe in words how to draw a labelled %s diagram%s%s: axes and labels, curves, the shift or movement, new equilibrium or points, and what it shows.",v[0],v[1][0]?" showing ":"",v[1]);break;
    default:return false;
    }
    return strlen(out)<size-1;
}

int task_calculate(task_id id,const char v[][TASK_VALUE],char *out,size_t size) {
    (void)id;(void)v;if(size)out[0]=0;return 0;
}
