import pandas as pd
import matplotlib.pyplot as plt

s = pd.read_csv('sales.csv')
print(s[(s['region'] == 'East') & (s['amount'] >= 100)])
print(s[['region', 'amount']])
print(s.groupby(['region'], as_index=False)['amount'].sum())
s = s.sort_values(by=['region', 'amount'], ascending=[False, True])
s['discounted'] = s['amount'] * 0.9
print(s.head(5))
print(s.iloc[2:])
print(s.describe(include='all'))
s.to_csv('out.csv', index=False)
