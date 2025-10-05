#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_NODES 100 //最大駅数（IDは1からMAX_NODESまでを想定）
#define MAX_EDGES 500 //最大路線数
#define MAX_PATH_LENGTH MAX_NODES //最大経路の長さ

//路線の構造体
typedef struct{
    int to; //行き先のノードID
    double distance; //距離
} Edge;

//グラフの隣接リスト
Edge adj[MAX_NODES+1][MAX_NODES];
int edge_count[MAX_NODES+1]={0}; //各ノードからの辺の数

int max_node_id=0; //グラフに存在する最大のノードID
int visited[MAX_NODES+1]; //ノードを訪問したかどうか (1:訪問済み, 0:未訪問)
double max_distance=-1.0; //見つかった最長距離
int best_path[MAX_PATH_LENGTH]; //最長経路のノードIDを保存
int best_path_len=0; //最長経路の長さ


//文字列から空白を読み飛ばし、次の数値を読み取る関数
int skip_space(FILE *fp){
    int c;
    while ((c=fgetc(fp))!=EOF){
        if (c!=' ' && c!=','){ //空白とカンマをスキップ
            ungetc(c,fp);
            return 1;
        }
    }
    return 0;
}

//深さ優先探索による全探索
void dfs(int current_node, double current_distance, int path[], int path_len){
    //現在の経路がこれまでの最長経路より長ければ更新
    if (current_distance>max_distance){
        max_distance=current_distance;
        best_path_len=path_len;
        memcpy(best_path, path, sizeof(int) * path_len); //経路をコピー
    }

    //現在のノードから接続しているすべての辺をチェック
    for (int i=0;i<edge_count[current_node];i++){
        Edge next_edge=adj[current_node][i];
        int next_node=next_edge.to;
        double distance=next_edge.distance;

        //次のノードが未訪問であれば進む
        if (!visited[next_node]){
            visited[next_node]=1; //訪問済みにする
            path[path_len]=next_node; //経路に追加

            // 次の探索へ
            dfs(next_node,current_distance+distance,path,path_len+1);

            visited[next_node] = 0;
        }
    }
}


int main(){
    int from_id, to_id;
    double distance;
    int input_success;

    //入力データの読み込みとグラフ構築
    while (1) {
        //始点ID,終点ID,距離を読み込む
        if (!skip_space(stdin) || scanf("%d", &from_id)!=1){
            break;
        }
        
        if (!skip_space(stdin) || scanf("%d", &to_id)!=1){
            break;
        }
        
        if (!skip_space(stdin) || scanf("%lf", &distance)!=1){
            break;
        }

        //ノードIDの最大値を更新
        if(from_id>max_node_id) max_node_id=from_id;
        if(to_id>max_node_id) max_node_id=to_id;

        // グラフに辺を追加
        // from_id -> to_id
        if(from_id <= MAX_NODES && edge_count[from_id]<MAX_NODES){
            adj[from_id][edge_count[from_id]].to=to_id;
            adj[from_id][edge_count[from_id]].distance=distance;
            edge_count[from_id]++;
        }

        // to_id -> from_id
        if (to_id<= MAX_NODES && edge_count[to_id]<MAX_NODES){
            adj[to_id][edge_count[to_id]].to=from_id;
            adj[to_id][edge_count[to_id]].distance=distance;
            edge_count[to_id]++;
        }
    }

    int current_path[MAX_PATH_LENGTH]; //現在の探索経路
    
    //すべてのノードを始点候補とする
    for (int start_node=1; start_node<=max_node_id; start_node++){
        memset(visited, 0, sizeof(visited));
        
        //始点の設定
        visited[start_node]=1; //始点を訪問済みにする
        current_path[0]=start_node; //経路の最初のノードを始点とする
        
        dfs(start_node, 0.0, current_path, 1);
    }

    //結果の出力
    if (best_path_len>0){
        for (int i = 0; i<best_path_len; i++) {
            printf("%d\n", best_path[i]);
        }
    } else {
        //経路が見つからなかった場合
        printf("経路が見つかりませんでした。\n"); 
    }
    
    return 0;
}