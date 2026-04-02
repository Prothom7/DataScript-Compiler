import pandas as pd
import matplotlib.pyplot as plt

s = pd.read_csv('sales.csv')
c = pd.read_csv('customers.csv')
print(s[(s['region'] == 'East') & (~(s['amount'] < 100))])
print(s[['id', 'region', 'amount']])
print(s.groupby(['region'], as_index=False)['amount'].sum())
s = s.sort_values(by=['region', 'amount'], ascending=[False, True])
merged = s.merge(c, left_on='id', right_on='id', how='inner')
s['discounted'] = s['amount'] * 0.9
print(s)
print(s.head(3))
print(s.tail(2))
print(s.head(5))
print(s.iloc[1:])
s = s.rename(columns={'region': 'sales_region'})
s = s.drop(columns=['sales_region'])
print(s.describe(include='all'))
s.to_csv('out_capabilities.csv', index=False)
