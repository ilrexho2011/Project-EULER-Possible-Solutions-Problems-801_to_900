#include<bits/stdc++.h>

int main(){
	int const numBit=28;
	std::vector<char> isComposite(1<<numBit);

	auto const xorProduct=[&](int i, int j)->int{
		auto p=0;
		auto tmp=j;
		while(tmp){
			p^=i<<__builtin_ctz(tmp);
			tmp-=1<<__builtin_ctz(tmp);
		}
		return p;
	};

	int count=int(5e6);

	for(int i=2; i<int(isComposite.size()); i++) if(not isComposite[i]){

		count--;
		if(count==0){
			std::cout<<i<<'\n';
			break;
		}

		auto const limit=(1<<(numBit-(31^__builtin_clz(i))));
		for(int j=2; j<limit; j++){
			isComposite[xorProduct(i, j)]=true;
		}
	}
}
