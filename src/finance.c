// RupeeSense financial core — C source, also compiled to WebAssembly for the browser.
#include <stdint.h>

__attribute__((visibility("default"))) double rs_balance(double opening, double income, double expenses) {
  return opening + income - expenses;
}
__attribute__((visibility("default"))) double rs_total_expenses(double *amounts, int count) {
  double total = 0; for (int i=0;i<count;i++) total += amounts[i]; return total;
}
__attribute__((visibility("default"))) double rs_month_end(double current_balance, double daily_average, int days_remaining) {
  return current_balance - (daily_average * days_remaining);
}
__attribute__((visibility("default"))) double rs_savings_rate(double income, double expenses) {
  if (income <= 0) return 0; return ((income-expenses)/income)*100.0;
}
__attribute__((visibility("default"))) double rs_budget_remaining(double budget, double spent) { return budget-spent; }
__attribute__((visibility("default"))) double rs_transaction_net(double amount, int is_income) { return is_income ? amount : -amount; }

// ---- Expanded budgeting toolkit ------------------------------------------------
// These functions are intentionally kept independent of libc so the file can be
// compiled for a small WASM module or a native command-line program.
typedef struct { double amount; int type; } RsTransaction; // type: 1 income, 0 expense
typedef struct { double limit; double spent; } RsBudget;
typedef struct { double opening; double income; double expenses; double savings_goal; } RsMonth;

__attribute__((visibility("default"))) int rs_is_valid_amount(double amount) { return amount > 0.0; }
__attribute__((visibility("default"))) double rs_month_net(RsMonth m) { return m.income - m.expenses; }
__attribute__((visibility("default"))) double rs_month_close(RsMonth m) { return m.opening + m.income - m.expenses; }
__attribute__((visibility("default"))) double rs_goal_gap(RsMonth m) { return m.savings_goal - (m.income - m.expenses); }
__attribute__((visibility("default"))) int rs_goal_met(RsMonth m) { return (m.income-m.expenses) >= m.savings_goal; }
__attribute__((visibility("default"))) double rs_budget_used(RsBudget b) { return b.limit <= 0 ? 0 : b.spent/b.limit*100.0; }
__attribute__((visibility("default"))) int rs_budget_over(RsBudget b) { return b.spent > b.limit; }
__attribute__((visibility("default"))) double rs_budget_left(RsBudget b) { return b.limit-b.spent; }
__attribute__((visibility("default"))) double rs_average(const double *values, int count) {
  if (!values || count <= 0) return 0.0; double s=0.0; for(int i=0;i<count;i++) s+=values[i]; return s/count;
}
__attribute__((visibility("default"))) double rs_minimum(const double *values, int count) {
  if (!values || count <= 0) return 0.0; double v=values[0]; for(int i=1;i<count;i++) if(values[i]<v)v=values[i]; return v;
}
__attribute__((visibility("default"))) double rs_maximum(const double *values, int count) {
  if (!values || count <= 0) return 0.0; double v=values[0]; for(int i=1;i<count;i++) if(values[i]>v)v=values[i]; return v;
}
__attribute__((visibility("default"))) double rs_sum(const double *values, int count) {
  if (!values || count <= 0) return 0.0; double s=0.0; for(int i=0;i<count;i++)s+=values[i]; return s;
}
__attribute__((visibility("default"))) int rs_count_type(const RsTransaction *items, int count, int type) {
  int n=0; if(!items||count<=0)return 0; for(int i=0;i<count;i++) if(items[i].type==type)n++; return n;
}
__attribute__((visibility("default"))) double rs_total_type(const RsTransaction *items, int count, int type) {
  double total=0; if(!items||count<=0)return 0; for(int i=0;i<count;i++) if(items[i].type==type)total+=items[i].amount; return total;
}
__attribute__((visibility("default"))) double rs_net_transactions(const RsTransaction *items, int count) {
  if(!items||count<=0)return 0; double n=0; for(int i=0;i<count;i++)n+=items[i].type?items[i].amount:-items[i].amount; return n;
}
__attribute__((visibility("default"))) double rs_expense_share(double category, double total) {
  if(total<=0)return 0; return category/total*100.0;
}
__attribute__((visibility("default"))) double rs_safe_spend(double income, double savings_target, double fixed_costs) {
  return income-savings_target-fixed_costs;
}
__attribute__((visibility("default"))) double rs_daily_budget(double remaining, int days) {
  if(days<=0)return remaining; return remaining/days;
}
__attribute__((visibility("default"))) double rs_forecast_expenses(double daily_spend, int days) {
  if(days<0)days=0; return daily_spend*days;
}
__attribute__((visibility("default"))) double rs_forecast_balance(double current, double income_pending, double daily_spend, int days) {
  return current+income_pending-rs_forecast_expenses(daily_spend,days);
}
__attribute__((visibility("default"))) double rs_expense_change(double current, double previous) {
  if(previous==0)return current==0?0:100; return (current-previous)/previous*100.0;
}
__attribute__((visibility("default"))) int rs_is_positive(double value) { return value>0; }
__attribute__((visibility("default"))) int rs_is_negative(double value) { return value<0; }
__attribute__((visibility("default"))) int rs_is_zero(double value) { return value==0; }
__attribute__((visibility("default"))) double rs_round_rupee(double value) { return (double)((int)(value+0.5)); }
__attribute__((visibility("default"))) double rs_percent_of(double part, double whole) { return whole==0?0:part/whole*100.0; }
__attribute__((visibility("default"))) double rs_remaining_percent(double spent, double limit) { return limit<=0?0:(limit-spent)/limit*100.0; }
__attribute__((visibility("default"))) double rs_savings_from_income(double income, double savings_rate) { return income*savings_rate/100.0; }
__attribute__((visibility("default"))) double rs_income_after_tax(double gross, double tax_percent) { return gross-gross*tax_percent/100.0; }
__attribute__((visibility("default"))) double rs_add(double a, double b) { return a+b; }
__attribute__((visibility("default"))) double rs_subtract(double a, double b) { return a-b; }
__attribute__((visibility("default"))) double rs_multiply(double a, double b) { return a*b; }
__attribute__((visibility("default"))) double rs_divide(double a, double b) { return b==0?0:a/b; }
__attribute__((visibility("default"))) double rs_clamp_min(double value, double min_value) { return value<min_value?min_value:value; }
__attribute__((visibility("default"))) double rs_clamp_max(double value, double max_value) { return value>max_value?max_value:value; }
__attribute__((visibility("default"))) double rs_clamp(double value, double min_value, double max_value) {
  if(value<min_value)return min_value; if(value>max_value)return max_value; return value;
}
__attribute__((visibility("default"))) int rs_days_in_month(int month, int leap_year) {
  if(month==2)return leap_year?29:28; if(month==4||month==6||month==9||month==11)return 30; if(month>=1&&month<=12)return 31; return 0;
}
__attribute__((visibility("default"))) int rs_is_leap_year(int year) { return year%400==0||(year%4==0&&year%100!=0); }
__attribute__((visibility("default"))) int rs_days_left(int day, int month, int year) {
  int days=rs_days_in_month(month,rs_is_leap_year(year)); if(day<1||day>days)return -1; return days-day;
}
__attribute__((visibility("default"))) double rs_weekly_to_monthly(double weekly) { return weekly*52.0/12.0; }
__attribute__((visibility("default"))) double rs_monthly_to_yearly(double monthly) { return monthly*12.0; }
__attribute__((visibility("default"))) double rs_yearly_to_monthly(double yearly) { return yearly/12.0; }
__attribute__((visibility("default"))) double rs_monthly_to_daily(double monthly, int days) { return days<=0?0:monthly/days; }
__attribute__((visibility("default"))) double rs_transaction_total(const double *amounts, int count) { return rs_sum(amounts,count); }
__attribute__((visibility("default"))) double rs_transaction_average(const double *amounts, int count) { return rs_average(amounts,count); }
__attribute__((visibility("default"))) double rs_transaction_largest(const double *amounts, int count) { return rs_maximum(amounts,count); }
__attribute__((visibility("default"))) double rs_transaction_smallest(const double *amounts, int count) { return rs_minimum(amounts,count); }
__attribute__((visibility("default"))) double rs_emergency_fund_target(double monthly_needs, int months) { return monthly_needs*months; }
__attribute__((visibility("default"))) double rs_emergency_fund_progress(double saved, double target) { return target<=0?0:rs_clamp(saved/target*100.0,0,100); }
__attribute__((visibility("default"))) double rs_debt_payment_remaining(double debt, double payment) { return rs_clamp_min(debt-payment,0); }
__attribute__((visibility("default"))) double rs_simple_interest(double principal, double rate, double years) { return principal*rate*years/100.0; }
__attribute__((visibility("default"))) double rs_compound_total(double principal, double rate, int periods, int years) {
  double base=1.0+rate/periods; double factor=1.0; int n=periods*years; for(int i=0;i<n;i++)factor*=base; return principal*factor;
}
__attribute__((visibility("default"))) double rs_compound_interest(double principal, double rate, int periods, int years) {
  return rs_compound_total(principal,rate,periods,years)-principal;
}
__attribute__((visibility("default"))) double rs_inflated_cost(double present_cost, double annual_rate, int years) {
  return rs_compound_total(present_cost,annual_rate/100.0,1,years);
}
__attribute__((visibility("default"))) double rs_goal_monthly_contribution(double target, double already_saved, int months) {
  return months<=0?target-already_saved:rs_clamp_min(target-already_saved,0)/months;
}
__attribute__((visibility("default"))) double rs_cashflow_ratio(double income, double expenses) { return expenses==0?0:income/expenses; }
__attribute__((visibility("default"))) int rs_cashflow_healthy(double income, double expenses) { return income>=expenses; }
__attribute__((visibility("default"))) double rs_discretionary(double income, double essentials, double savings) { return income-essentials-savings; }
__attribute__((visibility("default"))) double rs_fixed_cost_ratio(double fixed, double income) { return income<=0?0:fixed/income*100.0; }
__attribute__((visibility("default"))) double rs_variable_cost_ratio(double variable, double income) { return income<=0?0:variable/income*100.0; }
__attribute__((visibility("default"))) double rs_monthly_savings_goal(double annual_goal) { return annual_goal/12.0; }
__attribute__((visibility("default"))) double rs_savings_progress(double saved, double goal) { return goal<=0?0:rs_clamp(saved/goal*100.0,0,100); }
__attribute__((visibility("default"))) double rs_total_bills(const double *bills, int count) { return rs_sum(bills,count); }
__attribute__((visibility("default"))) double rs_total_subscriptions(const double *subscriptions, int count) { return rs_sum(subscriptions,count); }
__attribute__((visibility("default"))) double rs_disposable_income(double income, double bills, double savings) { return income-bills-savings; }
__attribute__((visibility("default"))) double rs_net_worth(double assets, double liabilities) { return assets-liabilities; }
__attribute__((visibility("default"))) double rs_asset_total(const double *assets, int count) { return rs_sum(assets,count); }
__attribute__((visibility("default"))) double rs_liability_total(const double *liabilities, int count) { return rs_sum(liabilities,count); }
__attribute__((visibility("default"))) double rs_monthly_debt_ratio(double payment, double income) { return income<=0?0:payment/income*100.0; }
__attribute__((visibility("default"))) double rs_affordability(double cost, double balance) { return balance-cost; }
__attribute__((visibility("default"))) int rs_can_afford(double cost, double balance) { return cost<=balance; }
__attribute__((visibility("default"))) double rs_category_budget(double total_budget, double category_percent) { return total_budget*category_percent/100.0; }
__attribute__((visibility("default"))) double rs_over_budget_amount(double spent, double limit) { return rs_clamp_min(spent-limit,0); }
__attribute__((visibility("default"))) double rs_under_budget_amount(double spent, double limit) { return rs_clamp_min(limit-spent,0); }
__attribute__((visibility("default"))) double rs_daily_savings(double target, int days) { return days<=0?target:target/days; }
__attribute__((visibility("default"))) double rs_daily_expense_cap(double monthly_income, double monthly_fixed, double monthly_savings, int days) { return days<=0?0:(monthly_income-monthly_fixed-monthly_savings)/days; }
__attribute__((visibility("default"))) double rs_expense_forecast_from_history(double history_total, int history_days, int forecast_days) { return history_days<=0?0:history_total/history_days*forecast_days; }
__attribute__((visibility("default"))) double rs_income_forecast_from_history(double income_total, int history_days, int forecast_days) { return history_days<=0?0:income_total/history_days*forecast_days; }
__attribute__((visibility("default"))) double rs_balance_forecast_from_history(double balance, double income_rate, double expense_rate, int days) { return balance+(income_rate-expense_rate)*days; }
__attribute__((visibility("default"))) double rs_savings_forecast(double current_savings, double monthly_addition, int months) { return current_savings+monthly_addition*months; }
__attribute__((visibility("default"))) double rs_category_average(const double *category_values, int entries) { return rs_average(category_values,entries); }
__attribute__((visibility("default"))) double rs_category_median(const double *values, int count) {
  if(!values||count<=0)return 0; double copy[256]; int n=count>256?256:count; for(int i=0;i<n;i++)copy[i]=values[i]; for(int i=0;i<n;i++)for(int j=i+1;j<n;j++)if(copy[j]<copy[i]){double t=copy[i];copy[i]=copy[j];copy[j]=t;} return n%2?copy[n/2]:(copy[n/2-1]+copy[n/2])/2.0;
}
__attribute__((visibility("default"))) double rs_outlier_threshold(double average, double factor) { return average*factor; }
__attribute__((visibility("default"))) int rs_is_spending_outlier(double amount, double average, double factor) { return amount>rs_outlier_threshold(average,factor); }
__attribute__((visibility("default"))) double rs_round_percent(double value) { return (double)((int)(value+0.5)); }
__attribute__((visibility("default"))) double rs_money_weighted_average(const double *amounts, const double *weights, int count) {
  if(!amounts||!weights||count<=0)return 0; double sum=0,w=0; for(int i=0;i<count;i++){sum+=amounts[i]*weights[i];w+=weights[i];} return w==0?0:sum/w;
}
__attribute__((visibility("default"))) double rs_balance_after_purchase(double balance, double purchase) { return balance-purchase; }
__attribute__((visibility("default"))) double rs_balance_after_refund(double balance, double refund) { return balance+refund; }
__attribute__((visibility("default"))) double rs_balance_after_payday(double balance, double salary) { return balance+salary; }
__attribute__((visibility("default"))) double rs_balance_after_bill(double balance, double bill) { return balance-bill; }
__attribute__((visibility("default"))) double rs_safe_withdrawal(double balance, double reserve) { return rs_clamp_min(balance-reserve,0); }
__attribute__((visibility("default"))) double rs_safe_reserve_ratio(double reserve, double monthly_expenses) { return monthly_expenses<=0?0:reserve/monthly_expenses; }
__attribute__((visibility("default"))) double rs_monthly_runway(double balance, double expenses) { return expenses<=0?0:balance/expenses; }
__attribute__((visibility("default"))) double rs_yearly_expense(double monthly_expense) { return monthly_expense*12.0; }
__attribute__((visibility("default"))) double rs_yearly_income(double monthly_income) { return monthly_income*12.0; }
__attribute__((visibility("default"))) double rs_yearly_savings(double monthly_savings) { return monthly_savings*12.0; }
__attribute__((visibility("default"))) double rs_three_month_reserve(double monthly_needs) { return monthly_needs*3.0; }
__attribute__((visibility("default"))) double rs_six_month_reserve(double monthly_needs) { return monthly_needs*6.0; }
__attribute__((visibility("default"))) double rs_twelve_month_reserve(double monthly_needs) { return monthly_needs*12.0; }
__attribute__((visibility("default"))) double rs_total_income_sources(const double *values, int count) { return rs_sum(values,count); }
__attribute__((visibility("default"))) double rs_total_spending_categories(const double *values, int count) { return rs_sum(values,count); }
__attribute__((visibility("default"))) double rs_income_minus_fixed(double income, double fixed) { return income-fixed; }
__attribute__((visibility("default"))) double rs_income_minus_essentials(double income, double essentials) { return income-essentials; }
__attribute__((visibility("default"))) double rs_monthly_interest(double balance, double annual_rate) { return balance*annual_rate/1200.0; }
__attribute__((visibility("default"))) double rs_percentage_points(double current, double previous) { return current-previous; }
__attribute__((visibility("default"))) double rs_transaction_fee(double amount, double fee_rate) { return amount*fee_rate/100.0; }
__attribute__((visibility("default"))) double rs_amount_with_fee(double amount, double fee_rate) { return amount+rs_transaction_fee(amount,fee_rate); }
__attribute__((visibility("default"))) double rs_amount_after_fee(double amount, double fee_rate) { return amount-rs_transaction_fee(amount,fee_rate); }
__attribute__((visibility("default"))) double rs_split_bill(double bill, int people) { return people<=0?bill:bill/people; }
__attribute__((visibility("default"))) double rs_tip_amount(double bill, double tip_percent) { return bill*tip_percent/100.0; }
__attribute__((visibility("default"))) double rs_bill_with_tip(double bill, double tip_percent) { return bill+rs_tip_amount(bill,tip_percent); }
__attribute__((visibility("default"))) double rs_discount_amount(double price, double discount_percent) { return price*discount_percent/100.0; }
__attribute__((visibility("default"))) double rs_price_after_discount(double price, double discount_percent) { return price-rs_discount_amount(price,discount_percent); }
__attribute__((visibility("default"))) double rs_tax_amount(double price, double tax_percent) { return price*tax_percent/100.0; }
__attribute__((visibility("default"))) double rs_price_with_tax(double price, double tax_percent) { return price+rs_tax_amount(price,tax_percent); }
__attribute__((visibility("default"))) double rs_total_cost(double unit_cost, int quantity) { return unit_cost*quantity; }
__attribute__((visibility("default"))) double rs_total_savings(double first, double second, double third) { return first+second+third; }
__attribute__((visibility("default"))) double rs_balance_change(double before, double after) { return after-before; }
__attribute__((visibility("default"))) double rs_positive_balance(double balance) { return rs_clamp_min(balance,0); }
__attribute__((visibility("default"))) double rs_negative_balance(double balance) { return rs_clamp_max(balance,0); }
__attribute__((visibility("default"))) double rs_overspend_ratio(double spent, double budget) { return budget<=0?0:rs_clamp_min(spent-budget,0)/budget*100.0; }
__attribute__((visibility("default"))) double rs_budget_progress(double spent, double budget) { return budget<=0?0:rs_clamp(spent/budget*100.0,0,100); }
__attribute__((visibility("default"))) double rs_remaining_days_average(double total, int days) { return days<=0?0:total/days; }
__attribute__((visibility("default"))) double rs_round_two_decimals(double value) { return (double)((int)(value*100.0+0.5))/100.0; }
__attribute__((visibility("default"))) int rs_compare_amounts(double a, double b) { return a>b?1:(a<b?-1:0); }
__attribute__((visibility("default"))) double rs_larger_amount(double a, double b) { return a>b?a:b; }
__attribute__((visibility("default"))) double rs_smaller_amount(double a, double b) { return a<b?a:b; }
__attribute__((visibility("default"))) double rs_absolute_difference(double a, double b) { return a>b?a-b:b-a; }
__attribute__((visibility("default"))) double rs_absolute_value(double a) { return a<0?-a:a; }
__attribute__((visibility("default"))) double rs_positive_only(double value) { return value>0?value:0; }
__attribute__((visibility("default"))) double rs_negative_only(double value) { return value<0?value:0; }
__attribute__((visibility("default"))) double rs_income_growth(double current, double previous) { return previous==0?0:(current-previous)/previous*100.0; }
__attribute__((visibility("default"))) double rs_spending_growth(double current, double previous) { return previous==0?0:(current-previous)/previous*100.0; }
__attribute__((visibility("default"))) double rs_savings_growth(double current, double previous) { return previous==0?0:(current-previous)/previous*100.0; }
__attribute__((visibility("default"))) double rs_prorated_budget(double monthly_budget, int days_used, int days_in_month) { return days_in_month<=0?0:monthly_budget*days_used/days_in_month; }
__attribute__((visibility("default"))) double rs_prorated_remaining(double budget, double spent, int days_remaining, int days_in_month) { return rs_daily_budget(budget-spent,days_remaining); }
__attribute__((visibility("default"))) double rs_monthly_fixed_commitments(double rent, double utilities, double subscriptions, double loan) { return rent+utilities+subscriptions+loan; }
__attribute__((visibility("default"))) double rs_monthly_variable_commitments(double food, double transport, double shopping, double other) { return food+transport+shopping+other; }
__attribute__((visibility("default"))) double rs_total_commitments(double fixed, double variable) { return fixed+variable; }
__attribute__((visibility("default"))) double rs_monthly_free_cash(double income, double commitments, double saving_goal) { return income-commitments-saving_goal; }
__attribute__((visibility("default"))) double rs_cash_reserve_gap(double target, double current) { return rs_clamp_min(target-current,0); }
__attribute__((visibility("default"))) double rs_investment_gain(double current_value, double invested) { return current_value-invested; }
__attribute__((visibility("default"))) double rs_investment_return_percent(double current_value, double invested) { return invested<=0?0:(current_value-invested)/invested*100.0; }
__attribute__((visibility("default"))) double rs_portfolio_total(const double *values, int count) { return rs_sum(values,count); }
__attribute__((visibility("default"))) double rs_weight_percent(double value, double total) { return total<=0?0:value/total*100.0; }
__attribute__((visibility("default"))) double rs_goal_remaining(double target, double current) { return rs_clamp_min(target-current,0); }
__attribute__((visibility("default"))) double rs_goal_progress_percent(double target, double current) { return target<=0?0:rs_clamp(current/target*100.0,0,100); }
__attribute__((visibility("default"))) double rs_months_to_goal(double target, double current, double monthly) { return monthly<=0?0:rs_clamp_min(target-current,0)/monthly; }
__attribute__((visibility("default"))) double rs_days_to_goal(double target, double current, double daily) { return daily<=0?0:rs_clamp_min(target-current,0)/daily; }
__attribute__((visibility("default"))) double rs_annual_budget(double monthly_budget) { return monthly_budget*12.0; }
__attribute__((visibility("default"))) double rs_budget_monthly_average(double annual_budget) { return annual_budget/12.0; }
__attribute__((visibility("default"))) double rs_expense_per_person(double shared_expense, int people) { return people<=0?shared_expense:shared_expense/people; }
__attribute__((visibility("default"))) double rs_reimbursement_balance(double paid, double reimbursed) { return rs_clamp_min(paid-reimbursed,0); }
__attribute__((visibility("default"))) double rs_reimbursed_percent(double paid, double reimbursed) { return paid<=0?0:rs_clamp(reimbursed/paid*100.0,0,100); }
__attribute__((visibility("default"))) double rs_cash_in(double opening, double income) { return opening+income; }
__attribute__((visibility("default"))) double rs_cash_out(double available, double expense) { return available-expense; }
__attribute__((visibility("default"))) double rs_account_transfer(double source, double transfer) { return source-transfer; }
__attribute__((visibility("default"))) double rs_transfer_destination(double destination, double transfer) { return destination+transfer; }
__attribute__((visibility("default"))) double rs_currency_convert(double amount, double exchange_rate) { return amount*exchange_rate; }
__attribute__((visibility("default"))) double rs_currency_inverse(double amount, double exchange_rate) { return exchange_rate==0?0:amount/exchange_rate; }
__attribute__((visibility("default"))) double rs_interest_rate_monthly(double annual_percent) { return annual_percent/12.0; }
__attribute__((visibility("default"))) double rs_rate_decimal(double percent) { return percent/100.0; }
__attribute__((visibility("default"))) double rs_rate_percent(double decimal) { return decimal*100.0; }
__attribute__((visibility("default"))) double rs_payment_split(double amount, double percent) { return amount*percent/100.0; }
__attribute__((visibility("default"))) double rs_balance_split(double balance, double first_percent) { return balance*first_percent/100.0; }
__attribute__((visibility("default"))) double rs_monthly_payment_total(double payment, int months) { return payment*months; }
__attribute__((visibility("default"))) double rs_loan_principal_remaining(double principal, double paid) { return rs_clamp_min(principal-paid,0); }
__attribute__((visibility("default"))) double rs_loan_interest_total(double total_paid, double principal) { return total_paid-principal; }
__attribute__((visibility("default"))) double rs_financial_health_score(double savings_rate, double debt_ratio, double budget_score) { return rs_clamp((savings_rate*0.5)+(100.0-debt_ratio)*0.25+budget_score*0.25,0,100); }
__attribute__((visibility("default"))) double rs_health_score_savings(double rate) { return rs_clamp(rate,0,100); }
__attribute__((visibility("default"))) double rs_health_score_debt(double debt_ratio) { return rs_clamp(100-debt_ratio,0,100); }
__attribute__((visibility("default"))) double rs_health_score_budget(double spent, double budget) { return budget<=0?0:rs_clamp(100-spent/budget*100,0,100); }
__attribute__((visibility("default"))) double rs_average_daily_balance(double sum_of_daily_balances, int days) { return days<=0?0:sum_of_daily_balances/days; }
__attribute__((visibility("default"))) double rs_monthly_balance_change(double opening, double closing) { return closing-opening; }
__attribute__((visibility("default"))) double rs_percent_balance_change(double opening, double closing) { return opening==0?0:(closing-opening)/opening*100.0; }
__attribute__((visibility("default"))) double rs_expense_limit_for_savings(double income, double target_percent) { return income*(100.0-target_percent)/100.0; }
__attribute__((visibility("default"))) double rs_minimum_savings_amount(double income, double target_percent) { return income*target_percent/100.0; }
__attribute__((visibility("default"))) double rs_monthly_income_needed(double expenses, double savings_target) { return expenses+savings_target; }
__attribute__((visibility("default"))) double rs_income_surplus(double income, double needs) { return income-needs; }
__attribute__((visibility("default"))) double rs_income_deficit(double income, double needs) { return rs_clamp_min(needs-income,0); }
__attribute__((visibility("default"))) double rs_total_cash_accounts(double checking, double savings, double cash) { return checking+savings+cash; }
__attribute__((visibility("default"))) double rs_total_long_term_assets(double investments, double retirement, double property) { return investments+retirement+property; }
__attribute__((visibility("default"))) double rs_total_short_term_debt(double credit, double bills, double loans) { return credit+bills+loans; }
__attribute__((visibility("default"))) double rs_total_long_term_debt(double mortgage, double student, double other) { return mortgage+student+other; }
__attribute__((visibility("default"))) double rs_total_assets(double cash, double investments, double property) { return cash+investments+property; }
__attribute__((visibility("default"))) double rs_total_debts(double credit, double loans, double other) { return credit+loans+other; }
__attribute__((visibility("default"))) double rs_net_asset_value(double assets, double debt) { return assets-debt; }
__attribute__((visibility("default"))) double rs_transaction_weight(double amount, double total) { return total==0?0:amount/total; }
__attribute__((visibility("default"))) double rs_cash_flow_total(double income, double outflow) { return income-outflow; }
__attribute__((visibility("default"))) double rs_monthly_projection(double start, double net_monthly, int months) { return start+net_monthly*months; }
__attribute__((visibility("default"))) double rs_projection_difference(double expected, double actual) { return actual-expected; }
__attribute__((visibility("default"))) double rs_projection_accuracy(double forecast, double actual) { return actual==0?0:100.0-rs_absolute_value(forecast-actual)/rs_absolute_value(actual)*100.0; }
__attribute__((visibility("default"))) double rs_spending_per_day(double expenses, int days) { return days<=0?0:expenses/days; }
__attribute__((visibility("default"))) double rs_spending_per_week(double daily) { return daily*7.0; }
__attribute__((visibility("default"))) double rs_spending_per_month(double daily, int days) { return daily*days; }
__attribute__((visibility("default"))) double rs_spending_per_year(double daily) { return daily*365.0; }
__attribute__((visibility("default"))) double rs_weekly_income(double monthly) { return monthly*12.0/52.0; }
__attribute__((visibility("default"))) double rs_weekly_savings_goal(double monthly) { return monthly*12.0/52.0; }
__attribute__((visibility("default"))) double rs_weekly_expense_budget(double monthly) { return monthly*12.0/52.0; }
__attribute__((visibility("default"))) double rs_daily_income(double monthly) { return monthly*12.0/365.0; }
__attribute__((visibility("default"))) double rs_daily_savings_goal(double monthly) { return monthly*12.0/365.0; }
__attribute__((visibility("default"))) double rs_daily_expense_budget(double monthly) { return monthly*12.0/365.0; }
__attribute__((visibility("default"))) double rs_budget_variance(double budgeted, double actual) { return budgeted-actual; }
__attribute__((visibility("default"))) double rs_budget_variance_percent(double budgeted, double actual) { return budgeted==0?0:(budgeted-actual)/budgeted*100.0; }
__attribute__((visibility("default"))) double rs_actual_to_budget(double actual, double budgeted) { return budgeted==0?0:actual/budgeted*100.0; }
__attribute__((visibility("default"))) double rs_budget_savings(double budgeted, double actual) { return rs_clamp_min(budgeted-actual,0); }
__attribute__((visibility("default"))) double rs_budget_overrun(double budgeted, double actual) { return rs_clamp_min(actual-budgeted,0); }
__attribute__((visibility("default"))) double rs_cost_per_unit(double total, int units) { return units<=0?0:total/units; }
__attribute__((visibility("default"))) double rs_units_affordable(double balance, double unit_cost) { return unit_cost<=0?0:balance/unit_cost; }
__attribute__((visibility("default"))) double rs_savings_multiple(double saved, double monthly_expenses) { return monthly_expenses<=0?0:saved/monthly_expenses; }
__attribute__((visibility("default"))) double rs_percent_saved(double income, double expenses) { return income<=0?0:rs_clamp((income-expenses)/income*100.0,0,100); }
__attribute__((visibility("default"))) double rs_percent_spent(double income, double expenses) { return income<=0?0:expenses/income*100.0; }
__attribute__((visibility("default"))) double rs_balance_safety_margin(double balance, double minimum) { return balance-minimum; }
__attribute__((visibility("default"))) int rs_balance_is_safe(double balance, double minimum) { return balance>=minimum; }
__attribute__((visibility("default"))) double rs_savings_target_gap(double income, double savings, double target) { return target-(income-savings); }
__attribute__((visibility("default"))) double rs_total_monthly_income(double salary, double freelance, double other) { return salary+freelance+other; }
__attribute__((visibility("default"))) double rs_total_monthly_expenses(double housing, double food, double travel, double other) { return housing+food+travel+other; }
__attribute__((visibility("default"))) double rs_total_monthly_savings(double planned, double actual) { return planned+actual; }
__attribute__((visibility("default"))) double rs_monthly_balance(double income, double expenses) { return income-expenses; }
__attribute__((visibility("default"))) double rs_opening_balance(double prior_closing) { return prior_closing; }
__attribute__((visibility("default"))) double rs_closing_balance(double opening, double income, double expenses) { return opening+income-expenses; }
__attribute__((visibility("default"))) double rs_expense_total_from_categories(double a, double b, double c, double d, double e) { return a+b+c+d+e; }
__attribute__((visibility("default"))) double rs_income_total_from_sources(double a, double b, double c, double d) { return a+b+c+d; }
__attribute__((visibility("default"))) double rs_balance_percent_of_income(double balance, double income) { return income<=0?0:balance/income*100.0; }
__attribute__((visibility("default"))) double rs_expense_percent_of_budget(double expense, double budget) { return budget<=0?0:expense/budget*100.0; }
__attribute__((visibility("default"))) double rs_income_percent_of_target(double income, double target) { return target<=0?0:income/target*100.0; }
__attribute__((visibility("default"))) double rs_savings_percent_of_target(double savings, double target) { return target<=0?0:savings/target*100.0; }
__attribute__((visibility("default"))) double rs_spending_reduction_needed(double current, double target) { return rs_clamp_min(current-target,0); }
__attribute__((visibility("default"))) double rs_spending_reduction_percent(double current, double target) { return current<=0?0:rs_clamp_min(current-target,0)/current*100.0; }
__attribute__((visibility("default"))) double rs_savings_increase_needed(double current, double target) { return rs_clamp_min(target-current,0); }
__attribute__((visibility("default"))) double rs_income_increase_needed(double current, double target) { return rs_clamp_min(target-current,0); }
__attribute__((visibility("default"))) double rs_expense_headroom(double income, double expenses, double reserve) { return income-expenses-reserve; }
__attribute__((visibility("default"))) double rs_cashflow_headroom(double income, double expense_limit, double actual) { return expense_limit-actual; }
__attribute__((visibility("default"))) double rs_monthly_goal_progress(double goal, double contribution, int months) { return goal<=0?0:rs_clamp(contribution*months/goal*100.0,0,100.0); }
__attribute__((visibility("default"))) double rs_annual_goal_progress(double goal, double contribution) { return goal<=0?0:rs_clamp(contribution/goal*100.0,0,100.0); }
__attribute__((visibility("default"))) double rs_total_goal_contributions(const double *contributions, int count) { return rs_sum(contributions,count); }
__attribute__((visibility("default"))) double rs_contribution_average(const double *contributions, int count) { return rs_average(contributions,count); }
__attribute__((visibility("default"))) double rs_contribution_needed_per_period(double target, double current, int periods) { return periods<=0?target-current:rs_clamp_min(target-current,0)/periods; }
__attribute__((visibility("default"))) double rs_cashflow_margin(double income, double expenses) { return income<=0?0:(income-expenses)/income*100.0; }
__attribute__((visibility("default"))) double rs_cashflow_margin_amount(double income, double expenses) { return income-expenses; }
__attribute__((visibility("default"))) double rs_expense_margin(double budget, double expenses) { return budget-expenses; }
__attribute__((visibility("default"))) double rs_income_margin(double target, double income) { return income-target; }
__attribute__((visibility("default"))) double rs_balance_margin(double target, double balance) { return balance-target; }
__attribute__((visibility("default"))) double rs_amount_difference(double expected, double recorded) { return recorded-expected; }
__attribute__((visibility("default"))) double rs_expected_amount(double average, int count) { return average*count; }
__attribute__((visibility("default"))) double rs_recorded_average(double total, int count) { return count<=0?0:total/count; }
__attribute__((visibility("default"))) double rs_expected_total(double unit, int count) { return unit*count; }
__attribute__((visibility("default"))) double rs_total_recorded(const double *values, int count) { return rs_sum(values,count); }
__attribute__((visibility("default"))) double rs_total_expected(const double *values, int count) { return rs_sum(values,count); }
__attribute__((visibility("default"))) double rs_recorded_less_expected(double recorded, double expected) { return recorded-expected; }
__attribute__((visibility("default"))) double rs_recorded_more_expected(double recorded, double expected) { return recorded-expected; }
__attribute__((visibility("default"))) double rs_percent_difference(double a, double b) { return a==0?0:rs_absolute_value(b-a)/rs_absolute_value(a)*100.0; }
__attribute__((visibility("default"))) double rs_percentage_change(double from, double to) { return from==0?0:(to-from)/from*100.0; }
__attribute__((visibility("default"))) double rs_percent_change_absolute(double from, double to) { return from==0?0:rs_absolute_value(to-from)/rs_absolute_value(from)*100.0; }
__attribute__((visibility("default"))) double rs_average_change(const double *values, int count) { if(!values||count<2)return 0; double s=0; for(int i=1;i<count;i++)s+=values[i]-values[i-1]; return s/(count-1); }
__attribute__((visibility("default"))) double rs_total_change(const double *values, int count) { if(!values||count<2)return 0; return values[count-1]-values[0]; }
__attribute__((visibility("default"))) double rs_start_value(const double *values, int count) { return (!values||count<=0)?0:values[0]; }
__attribute__((visibility("default"))) double rs_end_value(const double *values, int count) { return (!values||count<=0)?0:values[count-1]; }
__attribute__((visibility("default"))) double rs_total_periods(int start, int end) { return end-start; }
__attribute__((visibility("default"))) double rs_period_average(double total, int periods) { return periods<=0?0:total/periods; }
__attribute__((visibility("default"))) double rs_period_total(double average, int periods) { return average*periods; }
__attribute__((visibility("default"))) double rs_annualized_rate(double period_rate, int periods) { return periods<=0?0:period_rate*periods; }
__attribute__((visibility("default"))) double rs_monthly_rate_from_annual(double annual_rate) { return annual_rate/12.0; }
__attribute__((visibility("default"))) double rs_daily_rate_from_annual(double annual_rate) { return annual_rate/365.0; }
__attribute__((visibility("default"))) double rs_total_interest_paid(double principal, double payment, int periods) { return payment*periods-principal; }
__attribute__((visibility("default"))) double rs_total_principal_paid(double payment, double interest, int periods) { return payment*periods-interest; }
__attribute__((visibility("default"))) double rs_total_loan_cost(double payment, int periods) { return payment*periods; }
__attribute__((visibility("default"))) double rs_debt_to_income(double debt_payment, double income) { return income<=0?0:debt_payment/income*100.0; }
__attribute__((visibility("default"))) double rs_income_to_expense(double income, double expense) { return expense<=0?0:income/expense; }
__attribute__((visibility("default"))) double rs_expense_to_income(double expense, double income) { return income<=0?0:expense/income; }
__attribute__((visibility("default"))) double rs_savings_to_expense(double savings, double expenses) { return expenses<=0?0:savings/expenses; }
__attribute__((visibility("default"))) double rs_reserve_to_income(double reserve, double income) { return income<=0?0:reserve/income; }
__attribute__((visibility("default"))) double rs_reserve_target_percent(double reserve, double target) { return target<=0?0:rs_clamp(reserve/target*100.0,0,100); }
__attribute__((visibility("default"))) double rs_reserve_remaining(double target, double reserve) { return rs_clamp_min(target-reserve,0); }
__attribute__((visibility("default"))) double rs_reserve_months_remaining(double target, double reserve, double monthly) { return monthly<=0?0:rs_clamp_min(target-reserve,0)/monthly; }
__attribute__((visibility("default"))) double rs_monthly_expense_need(double annual, int months) { return months<=0?0:annual/months; }
__attribute__((visibility("default"))) double rs_expense_allowance(double income, double fixed, double savings) { return income-fixed-savings; }
__attribute__((visibility("default"))) double rs_allowance_remaining(double allowance, double spent) { return allowance-spent; }
__attribute__((visibility("default"))) double rs_allowance_used_percent(double allowance, double spent) { return allowance<=0?0:spent/allowance*100.0; }
__attribute__((visibility("default"))) double rs_spending_remaining_percent(double allowance, double spent) { return allowance<=0?0:rs_clamp((allowance-spent)/allowance*100.0,0,100); }
__attribute__((visibility("default"))) double rs_monthly_spending_target(double annual, int months) { return months<=0?0:annual/months; }
__attribute__((visibility("default"))) double rs_monthly_income_target(double annual, int months) { return months<=0?0:annual/months; }
__attribute__((visibility("default"))) double rs_monthly_balance_target(double annual, int months) { return months<=0?0:annual/months; }
__attribute__((visibility("default"))) double rs_daily_balance_target(double monthly, int days) { return days<=0?0:monthly/days; }
__attribute__((visibility("default"))) double rs_daily_income_target(double monthly, int days) { return days<=0?0:monthly/days; }
__attribute__((visibility("default"))) double rs_daily_expense_target(double monthly, int days) { return days<=0?0:monthly/days; }
__attribute__((visibility("default"))) double rs_transaction_average_amount(const double *values, int count) { return rs_average(values,count); }
__attribute__((visibility("default"))) double rs_transaction_sum_amount(const double *values, int count) { return rs_sum(values,count); }
__attribute__((visibility("default"))) double rs_transaction_min_amount(const double *values, int count) { return rs_minimum(values,count); }
__attribute__((visibility("default"))) double rs_transaction_max_amount(const double *values, int count) { return rs_maximum(values,count); }
__attribute__((visibility("default"))) double rs_income_transaction_average(const RsTransaction *items, int count) { return rs_total_type(items,count,1)/rs_count_type(items,count,1); }
__attribute__((visibility("default"))) double rs_expense_transaction_average(const RsTransaction *items, int count) { return rs_total_type(items,count,0)/rs_count_type(items,count,0); }
__attribute__((visibility("default"))) double rs_income_transaction_count(const RsTransaction *items, int count) { return rs_count_type(items,count,1); }
__attribute__((visibility("default"))) double rs_expense_transaction_count(const RsTransaction *items, int count) { return rs_count_type(items,count,0); }
__attribute__((visibility("default"))) double rs_total_transaction_count(int income_count, int expense_count) { return income_count+expense_count; }
__attribute__((visibility("default"))) double rs_average_transaction_size(double total, int count) { return count<=0?0:total/count; }
__attribute__((visibility("default"))) double rs_income_transaction_share(double income_count, double total_count) { return total_count<=0?0:income_count/total_count*100.0; }
__attribute__((visibility("default"))) double rs_expense_transaction_share(double expense_count, double total_count) { return total_count<=0?0:expense_count/total_count*100.0; }
__attribute__((visibility("default"))) double rs_expense_frequency_per_day(int count, int days) { return days<=0?0:(double)count/days; }
__attribute__((visibility("default"))) double rs_income_frequency_per_day(int count, int days) { return days<=0?0:(double)count/days; }
__attribute__((visibility("default"))) double rs_monthly_transaction_frequency(int count, int days) { return days<=0?0:(double)count/days*30.0; }
__attribute__((visibility("default"))) double rs_transaction_frequency_weekly(int count, int days) { return days<=0?0:(double)count/days*7.0; }
__attribute__((visibility("default"))) double rs_income_less_expense(double income, double expense) { return income-expense; }
__attribute__((visibility("default"))) double rs_expense_less_income(double expense, double income) { return expense-income; }
__attribute__((visibility("default"))) double rs_total_income_expenses_net(double income, double expenses) { return income-expenses; }
__attribute__((visibility("default"))) double rs_balance_with_net(double balance, double net) { return balance+net; }
__attribute__((visibility("default"))) double rs_budget_with_adjustment(double budget, double adjustment) { return budget+adjustment; }
__attribute__((visibility("default"))) double rs_expense_with_adjustment(double expense, double adjustment) { return expense+adjustment; }
__attribute__((visibility("default"))) double rs_income_with_adjustment(double income, double adjustment) { return income+adjustment; }
__attribute__((visibility("default"))) double rs_savings_with_adjustment(double savings, double adjustment) { return savings+adjustment; }
__attribute__((visibility("default"))) double rs_balance_with_adjustment(double balance, double adjustment) { return balance+adjustment; }
__attribute__((visibility("default"))) double rs_net_with_adjustment(double net, double adjustment) { return net+adjustment; }
__attribute__((visibility("default"))) double rs_goal_with_adjustment(double goal, double adjustment) { return goal+adjustment; }
__attribute__((visibility("default"))) double rs_target_with_adjustment(double target, double adjustment) { return target+adjustment; }
__attribute__((visibility("default"))) double rs_remaining_with_adjustment(double remaining, double adjustment) { return remaining+adjustment; }
__attribute__((visibility("default"))) double rs_total_with_adjustment(double total, double adjustment) { return total+adjustment; }
__attribute__((visibility("default"))) double rs_value_with_adjustment(double value, double adjustment) { return value+adjustment; }
__attribute__((visibility("default"))) double rs_money_with_adjustment(double money, double adjustment) { return money+adjustment; }
__attribute__((visibility("default"))) double rs_cash_with_adjustment(double cash, double adjustment) { return cash+adjustment; }
__attribute__((visibility("default"))) double rs_amount_with_adjustment(double amount, double adjustment) { return amount+adjustment; }
__attribute__((visibility("default"))) double rs_funds_with_adjustment(double funds, double adjustment) { return funds+adjustment; }
__attribute__((visibility("default"))) double rs_saldo_with_adjustment(double saldo, double adjustment) { return saldo+adjustment; }
__attribute__((visibility("default"))) double rs_available_with_adjustment(double available, double adjustment) { return available+adjustment; }
__attribute__((visibility("default"))) double rs_total_available(double opening, double income, double savings) { return opening+income-savings; }
__attribute__((visibility("default"))) double rs_remaining_available(double available, double spending) { return available-spending; }
__attribute__((visibility("default"))) double rs_ending_available(double available, double pending, double spending) { return available+pending-spending; }
__attribute__((visibility("default"))) double rs_expected_balance(double opening, double income, double spending) { return opening+income-spending; }
__attribute__((visibility("default"))) double rs_final_balance(double opening, double credits, double debits) { return opening+credits-debits; }
__attribute__((visibility("default"))) double rs_transaction_balance(double opening, double amount, int credit) { return opening+(credit?amount:-amount); }
__attribute__((visibility("default"))) double rs_credit_amount(double amount) { return amount>0?amount:0; }
__attribute__((visibility("default"))) double rs_debit_amount(double amount) { return amount>0?-amount:0; }
__attribute__((visibility("default"))) double rs_credit_total(const double *values, int count) { return rs_sum(values,count); }
__attribute__((visibility("default"))) double rs_debit_total(const double *values, int count) { return rs_sum(values,count); }
__attribute__((visibility("default"))) double rs_net_credit_debit(double credits, double debits) { return credits-debits; }
__attribute__((visibility("default"))) double rs_account_balance(double credits, double debits) { return credits-debits; }
__attribute__((visibility("default"))) double rs_wallet_balance(double opening, double cash_in, double cash_out) { return opening+cash_in-cash_out; }
__attribute__((visibility("default"))) double rs_cash_balance(double opening, double inflow, double outflow) { return opening+inflow-outflow; }
__attribute__((visibility("default"))) double rs_total_inflow(double salary, double side_income, double refund) { return salary+side_income+refund; }
__attribute__((visibility("default"))) double rs_total_outflow(double bills, double shopping, double transfers) { return bills+shopping+transfers; }
__attribute__((visibility("default"))) double rs_monthly_net_flow(double inflow, double outflow) { return inflow-outflow; }
__attribute__((visibility("default"))) double rs_cash_flow_forecast(double balance, double net_flow, int periods) { return balance+net_flow*periods; }
__attribute__((visibility("default"))) double rs_expense_forecast_total(double per_period, int periods) { return per_period*periods; }
__attribute__((visibility("default"))) double rs_income_forecast_total(double per_period, int periods) { return per_period*periods; }
__attribute__((visibility("default"))) double rs_savings_forecast_total(double per_period, int periods) { return per_period*periods; }
__attribute__((visibility("default"))) double rs_forecast_net_flow(double income, double expense) { return income-expense; }
__attribute__((visibility("default"))) double rs_forecast_remaining_balance(double current, double net_forecast) { return current+net_forecast; }
__attribute__((visibility("default"))) double rs_forecast_available(double balance, double income, double expense) { return balance+income-expense; }
__attribute__((visibility("default"))) double rs_forecast_after_savings(double balance, double income, double expense, double savings) { return balance+income-expense-savings; }
__attribute__((visibility("default"))) double rs_forecast_after_fixed(double balance, double income, double fixed, double variable) { return balance+income-fixed-variable; }
__attribute__((visibility("default"))) double rs_forecast_after_variable(double balance, double income, double variable) { return balance+income-variable; }
__attribute__((visibility("default"))) double rs_forecast_monthly_total(double opening, double income, double expenses) { return opening+income-expenses; }
__attribute__((visibility("default"))) double rs_forecast_daily_total(double opening, double income_daily, double expense_daily, int days) { return opening+(income_daily-expense_daily)*days; }
__attribute__((visibility("default"))) double rs_forecast_weekly_total(double opening, double income_weekly, double expense_weekly, int weeks) { return opening+(income_weekly-expense_weekly)*weeks; }
__attribute__((visibility("default"))) double rs_forecast_yearly_total(double opening, double income_yearly, double expense_yearly) { return opening+income_yearly-expense_yearly; }
__attribute__((visibility("default"))) double rs_forecast_growth(double starting, double rate, int periods) { return rs_compound_total(starting,rate,1,periods); }
__attribute__((visibility("default"))) double rs_forecast_linear(double starting, double change, int periods) { return starting+change*periods; }
__attribute__((visibility("default"))) double rs_forecast_difference(double optimistic, double conservative) { return optimistic-conservative; }
__attribute__((visibility("default"))) double rs_forecast_range_midpoint(double low, double high) { return (low+high)/2.0; }
__attribute__((visibility("default"))) double rs_forecast_range_width(double low, double high) { return high-low; }
__attribute__((visibility("default"))) double rs_forecast_confidence_percent(double confidence) { return rs_clamp(confidence,0,100); }
__attribute__((visibility("default"))) double rs_forecast_risk_percent(double risk) { return rs_clamp(risk,0,100); }
__attribute__((visibility("default"))) double rs_forecast_risk_amount(double balance, double risk_percent) { return balance*risk_percent/100.0; }
__attribute__((visibility("default"))) double rs_forecast_safe_amount(double balance, double risk_percent) { return balance*(100.0-risk_percent)/100.0; }
__attribute__((visibility("default"))) double rs_forecast_buffer(double balance, double minimum) { return balance-minimum; }
__attribute__((visibility("default"))) double rs_forecast_buffer_percent(double balance, double minimum) { return balance==0?0:(balance-minimum)/balance*100.0; }
__attribute__((visibility("default"))) double rs_forecast_buffer_needed(double minimum, double balance) { return rs_clamp_min(minimum-balance,0); }
__attribute__((visibility("default"))) double rs_forecast_months_cover(double balance, double monthly) { return monthly<=0?0:balance/monthly; }
__attribute__((visibility("default"))) double rs_forecast_days_cover(double balance, double daily) { return daily<=0?0:balance/daily; }
__attribute__((visibility("default"))) double rs_forecast_spend_limit(double balance, double reserve, int days) { return days<=0?0:rs_clamp_min(balance-reserve,0)/days; }
__attribute__((visibility("default"))) double rs_forecast_savings_limit(double income, double expenses) { return income-expenses; }
__attribute__((visibility("default"))) double rs_forecast_savings_percent(double income, double expenses) { return income<=0?0:(income-expenses)/income*100.0; }
__attribute__((visibility("default"))) double rs_forecast_expense_percent(double income, double expenses) { return income<=0?0:expenses/income*100.0; }
__attribute__((visibility("default"))) double rs_forecast_income_percent(double total, double income) { return total<=0?0:income/total*100.0; }
__attribute__((visibility("default"))) double rs_forecast_expense_percent_of_total(double total, double expense) { return total<=0?0:expense/total*100.0; }
__attribute__((visibility("default"))) double rs_forecast_category_share(double category, double total) { return total<=0?0:category/total*100.0; }
__attribute__((visibility("default"))) double rs_forecast_category_amount(double total, double share) { return total*share/100.0; }
__attribute__((visibility("default"))) double rs_forecast_category_budget(double budget, double share) { return budget*share/100.0; }
__attribute__((visibility("default"))) double rs_forecast_category_remaining(double budget, double spent) { return budget-spent; }
__attribute__((visibility("default"))) double rs_forecast_category_overage(double budget, double spent) { return rs_clamp_min(spent-budget,0); }
__attribute__((visibility("default"))) double rs_forecast_category_saving(double budget, double spent) { return rs_clamp_min(budget-spent,0); }
__attribute__((visibility("default"))) double rs_forecast_category_progress(double budget, double spent) { return budget<=0?0:rs_clamp(spent/budget*100.0,0,100.0); }
__attribute__((visibility("default"))) double rs_forecast_category_daily(double remaining, int days) { return days<=0?remaining:remaining/days; }
__attribute__((visibility("default"))) double rs_forecast_category_weekly(double daily) { return daily*7.0; }
__attribute__((visibility("default"))) double rs_forecast_category_monthly(double daily, int days) { return daily*days; }
__attribute__((visibility("default"))) double rs_forecast_category_yearly(double daily) { return daily*365.0; }
__attribute__((visibility("default"))) double rs_forecast_category_adjusted(double amount, double adjustment) { return amount+adjustment; }
__attribute__((visibility("default"))) double rs_forecast_category_scaled(double amount, double scale) { return amount*scale; }
__attribute__((visibility("default"))) double rs_forecast_category_ratio(double amount, double total) { return total<=0?0:amount/total; }
__attribute__((visibility("default"))) double rs_forecast_category_rate(double amount, int periods) { return periods<=0?0:amount/periods; }
__attribute__((visibility("default"))) double rs_forecast_category_sum(const double *values, int count) { return rs_sum(values,count); }
__attribute__((visibility("default"))) double rs_forecast_category_mean(const double *values, int count) { return rs_average(values,count); }
__attribute__((visibility("default"))) double rs_forecast_category_low(const double *values, int count) { return rs_minimum(values,count); }
__attribute__((visibility("default"))) double rs_forecast_category_high(const double *values, int count) { return rs_maximum(values,count); }
__attribute__((visibility("default"))) double rs_forecast_category_median(const double *values, int count) { return rs_category_median(values,count); }
__attribute__((visibility("default"))) double rs_forecast_category_range(const double *values, int count) { return rs_maximum(values,count)-rs_minimum(values,count); }
__attribute__((visibility("default"))) double rs_forecast_category_variance(const double *values, int count) { if(!values||count<=0)return 0; double mean=rs_average(values,count),sum=0; for(int i=0;i<count;i++){double d=values[i]-mean;sum+=d*d;} return sum/count; }
__attribute__((visibility("default"))) double rs_forecast_category_stddev(const double *values, int count) { double v=rs_forecast_category_variance(values,count); if(v<=0)return 0; double guess=v; for(int i=0;i<20;i++)guess=(guess+v/guess)/2.0; return guess; }
__attribute__((visibility("default"))) double rs_forecast_category_deviation(double value, double mean) { return value-mean; }
__attribute__((visibility("default"))) double rs_forecast_category_deviation_percent(double value, double mean) { return mean==0?0:(value-mean)/mean*100.0; }
__attribute__((visibility("default"))) double rs_forecast_category_zscore(double value, double mean, double stddev) { return stddev==0?0:(value-mean)/stddev; }
__attribute__((visibility("default"))) double rs_forecast_category_weighted(double value, double weight) { return value*weight; }
__attribute__((visibility("default"))) double rs_forecast_category_weight_sum(const double *weights, int count) { return rs_sum(weights,count); }
__attribute__((visibility("default"))) double rs_forecast_category_weighted_sum(const double *values, const double *weights, int count) { if(!values||!weights||count<=0)return 0; double sum=0; for(int i=0;i<count;i++)sum+=values[i]*weights[i]; return sum; }
__attribute__((visibility("default"))) double rs_forecast_category_weighted_mean(const double *values, const double *weights, int count) { return rs_money_weighted_average(values,weights,count); }
__attribute__((visibility("default"))) double rs_forecast_category_weighted_share(double value, double weighted_total) { return weighted_total<=0?0:value/weighted_total*100.0; }
__attribute__((visibility("default"))) double rs_forecast_category_weighted_budget(double budget, double share) { return budget*share/100.0; }
__attribute__((visibility("default"))) double rs_forecast_category_weighted_remaining(double budget, double spent) { return budget-spent; }
__attribute__((visibility("default"))) double rs_forecast_category_weighted_overage(double budget, double spent) { return rs_clamp_min(spent-budget,0); }
__attribute__((visibility("default"))) double rs_forecast_category_weighted_saving(double budget, double spent) { return rs_clamp_min(budget-spent,0); }
__attribute__((visibility("default"))) double rs_forecast_category_weighted_progress(double budget, double spent) { return budget<=0?0:rs_clamp(spent/budget*100.0,0,100.0); }
__attribute__((visibility("default"))) double rs_forecast_category_weighted_daily(double remaining, int days) { return days<=0?remaining:remaining/days; }
__attribute__((visibility("default"))) double rs_forecast_category_weighted_weekly(double daily) { return daily*7.0; }
__attribute__((visibility("default"))) double rs_forecast_category_weighted_monthly(double daily, int days) { return daily*days; }
__attribute__((visibility("default"))) double rs_forecast_category_weighted_yearly(double daily) { return daily*365.0; }
__attribute__((visibility("default"))) double rs_forecast_category_weighted_adjusted(double amount, double adjustment) { return amount+adjustment; }
__attribute__((visibility("default"))) double rs_forecast_category_weighted_scaled(double amount, double scale) { return amount*scale; }
__attribute__((visibility("default"))) double rs_forecast_category_weighted_ratio(double amount, double total) { return total<=0?0:amount/total; }
__attribute__((visibility("default"))) double rs_forecast_category_weighted_rate(double amount, int periods) { return periods<=0?0:amount/periods; }
