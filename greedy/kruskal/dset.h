#include <iostream>

using namespace std;

namespace dset
{
    class DSet
    {
    private:
        int *dset;

    public:
        DSet(int count)
        {
            dset = new int[count + 1];
            for (int i = 0; i <= count; i++)
                dset[i] = -1;
        }

        void Union(int v, int u)
        {
            if (this->dset[v] < this->dset[u])
            {
                this->dset[v] = this->dset[u] + this->dset[v];
                this->dset[u] = v;
            }
            else
            {
                this->dset[u] = this->dset[u] + this->dset[v];
                this->dset[v] = u;
            }
        }

        int FindParent(int u)
        {
            int x = u;

            while (this->dset[x] > 0)
                x = this->dset[x];

            return x;
        }
    };
}