// 4areamap.c -- the map of the story: the player chooses an area and one of its stages, and his friend Bob comments on it. Each area has a table of
// what he says and with which face (tAreaMap_msg).

#include "common.h"

StAREA_MSG tAreaMap_msg[6] = {
    {
        {
            "ヨウ、ブラザー待ってたぜ！", "これがお前の買ったロ−ライダーか！",
            "ずいぶんボロボロだけど心配はいらねーぜ！",
            "これなら上出来のベースカーだ。",
            "ＭＯＮＥＹ貯めてカッコよくしようぜ！", "よし！まずは試し乗りだ！"
        },
        { 1 }, { "ここが俺達の故郷サンディエゴだ。" }, { 0 }, { "EVENT発生コメント" }, { 0 },
        { "パーツ追加コメント" }, { 0 }, { "ＥＶＥＮＴ不可コメント２" }, { 0 },
        {
            {
                { "不可メッセージ" }, { 0 },
                { "このＳＴＲＥＥＴで、", "ランニングＨＯＰの練習をするか！" }, { 0 },
                { "パイロンの前でタイミング良く跳ねるんだぜ！" }, { 3 }
            },
            {
                { "不可メッセージ" }, { 0 },
                { "この広場でＨＯＰの練習をしてみようぜ！", "俺が相手になるぜ！" },
                { 0 }, { "△ボタンでタイミング良くＨＯＰするんだぜ！" }, { 3 }
            },
            {
                { "不可メッセージ" }, { 0 }, { "許可メッセージ" }, { 0 },
                { "そうこなくちゃ！じゃ行ってみるか！" }, { 3 }
            },
            {
                { "不可メッセージ" }, { 0 }, { "許可メッセージ" }, { 0 },
                { "そうこなくちゃ！じゃ行ってみるか！" }, { 3 }
            },
            {
                { "不可メッセージ" }, { 0 }, { "許可メッセージ" }, { 0 },
                { "そうこなくちゃ！じゃ行ってみるか！" }, { 3 }
            }
        }
    },
    {
        {
            "ここは俺達の育った故郷、サンディエゴだ。",
            "まぁ、サンディエゴと言っても・・・", "俺達の家は都心から離れた",
            "田舎町だからショボイもんだけどな！",
            "都会と違って遊びに行くところもねーけど、",
            "この車があれば毎日がハッピーだぜ！",
            "さっそくこの車で遊びに行こうぜ！"
        },
        { 0, 1 }, { "ここが俺達の故郷サンディエゴだ。" }, { 0 },
        {
            "さっきの試合を見ていたら", "この先ちょっと不安でな・・・",
            "ローライダーはカスタムパーツによって", "車の性能が大きく変化する。",
            "バッテリーを多く搭載すれば高くＨＯＰするし、",
            "サスペンションレベルを上げるだけでも・・・",
            "車の限界値が大きく上がる！",
            "性能だけでなくスイッチマンの腕も大事だ！", "そうだ！",
            "俺の持っているＤ２１も少し改造してあるんだ！",
            "俺のトラックを使って、", "高く飛ぶ感覚を身体で感じてくれ！",
            "このトラックで奴らともう一回戦ってみようぜ！",
            "さっそく行ってみるか！"
        },
        { 2, 0, 0, 0, 3, 0, 3 },
        {
            "おい、見ろよ！ここのＳＴＲＥＥＴじゃ",
            "俺達の顔を知らないヤツは誰も居ないぜ！しかもファンの子からこっそりと",
            "クチコミ情報の手紙をもらっちまったぜ！",
            "ＳＨＯＰで新しいミューラルペイントが", "入荷したってよ！"
        },
        { 0, 1 }, { "ＥＶＥＮＴに出るなら", "もう少し広場で遊んでからにしようぜ！" },
        { 0 },
        {
            {
                { "不可メッセージ" }, { 0 }, { "気軽にＳＴＲＥＥＴでも流しに行くか？" },
                { 0 }, { "そうこなくちゃ！じゃ行ってみるか！" }, { 3 }
            },
            {
                { "不可メッセージ" }, { 0 },
                { "そこの広場でみんなＨＯＰしてるぜ！", "俺達も行ってみるか？" }, { 0 },
                { "そうこなくちゃ！じゃ行ってみるか！" }, { 3 }
            },
            {
                { "不可メッセージ" }, { 0 },
                { "こっちではＤＡＮＣＥしているぜ！", "俺達も行ってみるか？" }, { 0 },
                { "そうこなくちゃ！じゃ行ってみるか！" }, { 3 }
            },
            {
                { "ＥＶＥＮＴ会場だ。", "ファンの少ない俺達にはまだ早いな・・・" },
                { 2 }, { "よし！俺達もＥＶＥＮＴに出てみるか！" }, { 0 },
                { "緊張するぜ！ついに俺達の出番だ！" }, { 3 }
            },
            {
                { "不可メッセージ" }, { 0 },
                { "オイ！みろよ！", "ホットレッグスショーだぜ！" }, { 1 },
                { "さすがホットレッグスショーだ！", "俺達も見に行こうぜ！" }, { 3 }
            }
        }
    },
    {
        {
            "昨日は楽しかったぜ！", "ＥＶＥＮＴで優勝できるなんてサイコーだぜ！",
            "でも、こんな田舎町で優勝してもな・・・",
            "ダウンタウンに繰り出してみるか？"
        },
        { 1, 3 },
        {
            "ここはロサンゼルスだ！",
            "俺達、田舎者にはびびってしまうほどの大都会だ！"
        },
        { 0 },
        {
            "ブラザー！", "だんだんうまくなってきたな。",
            "バッテリーやハイドロリクスを強化するだけで",
            "高くＨＯＰするようになるだろ！",
            "だけどローライダーはボロボロの外見よりも",
            "見た目もキレイにするともっとカッコよくなる！",
            "ＨＯＰする為の改造も大事だけど",
            "汚い車じゃ恥ずかしくてクルーズもできない！",
            "ＤＡＮＣＥだってボロボロの車でやるより",
            "キレイな車でバトルをすると一味違うぜ！",
            "俺のＤ２１もミューラルペイントかましてるぜ！",
            "キレイな車でバトルをするのは気持ちがいいぞ！",
            "そうだ！このＤ２１を使ってみろよ！", "なかなか気分爽快だぞ！",
            "ええ？壊したらもったいないって？", "気にするなよ！壊したっていいさ！",
            "またカスタムすればいいだけの話だろ！",
            "このＤ２１で思いっきり遊ぼうぜ！"
        },
        { 1, 0, 0, 2, 0, 0, 3, 1, 3 },
        {
            "やったぜ！ダウンタウンのＳＴＲＥＥＴで",
            "俺達の顔を知らないヤツは誰も居ないぜ！",
            "しかも、ファンから最近ベイサイドで人気の",
            "ホイール情報をＧＥＴしたぜ！", "早速、ＳＨＯＰに行ってみようぜ！"
        },
        { 1 },
        { "ＥＶＥＮＴに出るなら", "もっとダウンタウンを楽しんでからにしようぜ！" },
        { 0 },
        {
            {
                {
                    "この車で都会を流すには、もう少し改造しないと",
                    "恥ずかしくて流せないぜ・・・"
                },
                { 2 }, { "まぁ、気軽にＳＴＲＥＥＴでも流しに行くか？" }, { 0 },
                { "そうこなくちゃ！じゃ行ってみるか！" }, { 3 }
            },
            {
                { "不可メッセージ" }, { 0 },
                { "そこの広場でＨＯＰしてるぜ！", "俺達も合流するか？" }, { 0 },
                { "そうこなくちゃ！じゃ行ってみるか！" }, { 3 }
            },
            {
                { "不可メッセージ" }, { 0 },
                { "こっちはＤＡＮＣＥだ！", "行ってみるか？" }, { 0 },
                { "そうこなくちゃ！じゃ行ってみるか！" }, { 3 }
            },
            {
                { "ＥＶＥＮＴ会場だ。", "俺達にはまだ早いな・・・" }, { 2 },
                { "俺達もＥＶＥＮＴに出てみるか？" }, { 0 },
                { "よし！俺達の出番だぜ！" }, { 3 }
            },
            {
                { "不可メッセージ" }, { 0 },
                { "オイ！", "ダウンタウンのホットレッグスショーだぜ！" }, { 1 },
                { "俺達も見に行こうぜ！" }, { 3 }
            }
        }
    },
    {
        {
            "すげーぜ！ダウンタウンの大会で優勝だぜ！",
            "俺達最強だぜ！俺達カッコいいぜ！",
            "そうだ！ベイサイドにいってみないか？",
            "最強の俺達ならベイサイドでモテモテだぞ！"
        },
        { 1, 3 },
        {
            "ここは西海岸に面したサンフランシスコだ！",
            "海岸やヨットハーバーが建ち並ぶベイエリアだ。"
        },
        { 0 },
        {
            "よう！ブラザー！", "さすがにベイエリアは清々しいぜ！",
            "俺達の車もかなりカッコよくはなってきたけど",
            "せっかくベイサイドに来たんだから・・・",
            "女の子がキャーキャーいう車で流そうぜ！",
            "今日は俺が昔のダチから車を借りてきたぜ！",
            "この車ならきっと注目されるぞ！", "さっそく流してみないか？", "ええ？",
            "ベイサイドだからナンパ目当てなのかって？", "おいおい！",
            "そうじゃないって！", "俺達のファンを増やして",
            "大会で応援してもらいたいからだよ！",
            "まぁ、ナンパでもどっちでもいいんだけどよ！",
            "とにかく遊びに行こうぜ！", "クルーズ！クルーズ！"
        },
        { 1, 0, 0, 3, 0, 2, 0, 3, 3 },
        {
            "ベイサイドで俺達は超人気者だぜ！",
            "海の似合うローライダーは俺達だけだ！",
            "しかも、ファンから最近スラムで人気の",
            "ミューラルペイントの情報をもらったぜ！",
            "早速、ＳＨＯＰに行ってみようぜ！"
        },
        { 1, 3 },
        {
            "ＥＶＥＮＴに出るにはちょっと早いな・・・",
            "まだまだベイサイドを遊び尽くしてないぜ！"
        },
        { 0 },
        {
            {
                { "不可メッセージ" }, { 0 },
                {
                    "ここは女の子が多いぜ！",
                    "まずはクルージングしてキャーキャー言わせるか！"
                },
                { 0 }, { "そうこなくちゃ！じゃ行ってみるか！" }, { 3 }
            },
            {
                { "俺達のファンが少ないから、", "ＳＴＲＥＥＴから流してみるか。" },
                { 2 }, { "ＨＯＰの会場でみんなが集まっているぜ！", "行ってみるか？" },
                { 0 }, { "そうこなくちゃ！じゃ行ってみようぜ！" }, { 3 }
            },
            {
                { "俺達のファンが少ないから、", "ＳＴＲＥＥＴから流してみるか。" },
                { 2 }, { "こっちのＤＡＮＣＥも盛り上がってるぜ！", "行ってみるか？" },
                { 0 }, { "そうこなくちゃ！じゃ行ってみようぜ！" }, { 3 }
            },
            {
                {
                    "ファンの少ない俺達だから、",
                    "まだＥＶＥＮＴに出るのは止めておこう・・・"
                },
                { 2 }, { "よし！俺達もＥＶＥＮＴに出てみるか？" }, { 0 },
                { "行くぜ！俺達の出番だ！" }, { 3 }
            },
            {
                { "不可メッセージ" }, { 0 },
                { "オイ！ベイサイドのホットレッグスショーだぜ！" }, { 1 },
                { "カッコイイ車にイイ女！たまらんねー！", "俺達も見に行こうぜ！" },
                { 3 }
            }
        }
    },
    {
        {
            "とうとうベイサイドで優勝したな！", "すげーぜ！",
            "でもローライダーの本場は", "こんなミーハーなもんじゃないんだぜ！",
            "このスラムエリアが本当の本場だ！",
            "彼らに認められれば真のローライダーと言える！",
            "よし！じゃあ行ってみるか！"
        },
        { 1, 0, 0, 3 },
        {
            "アメリカは広いだけにいろんな場所があり、",
            "スラム街といった危険なところもある。"
        },
        { 0 },
        {
            "おい！スラムはやっぱ怖え〜な・・・",
            "でも、ここで認められれば俺達も本物だぜ！",
            "今日はスゲー車を持ってきたぜ！",
            "兄貴の車なんだけど、これがイカしてるんだ！",
            "ローライダーはカスタムされた車でも",
            "センスが悪けりゃ悪く言われる時もある。", "だけどこの車は間違いなく",
            "このＳＴＲＥＥＴにピッタリだ！", "だから、どうしてもここで流したくて",
            "黙って借りてきちまったぜ！", "ええ？",
            "勝手に持ち出しちゃヤバイって？", "すぐ返しに行くから平気だよ！",
            "つーか！怒られる時は一緒だからな！"
        },
        { 2, 3, 0, 0, 3, 0, 1 },
        {
            "スラムで顔がきくなんてサイコーだぜ！",
            "大きなツラでスラムを歩けるしな。", "さっき、スラムのヤツらから",
            "最近人気のボディカラーの情報をもらったぜ！",
            "早速、ＳＨＯＰに行ってみようぜ！"
        },
        { 1 },
        { "まだスラムで遊び足りないな・・・", "ＥＶＥＮＴはまたにしようぜ！" },
        { 0 },
        {
            {
                {
                    "この車じゃＳＴＲＥＥＴは危険すぎるぜ！",
                    "もう少し改造してからの方がいいな・・・"
                },
                { 2 }, { "ちょっと危険だが行ってみるか？" }, { 0 },
                { "そうこなくちゃ！じゃ行ってみるか！" }, { 3 }
            },
            {
                { "不可メッセージ" }, { 0 },
                { "ＨＯＰで集まっているぜ！", "少し行ってみるか？" }, { 0 },
                { "そうこなくちゃ！じゃ行ってみるか！" }, { 3 }
            },
            {
                {
                    "ここのＤＡＮＣＥは半端じゃないぜ！",
                    "もっとファンを増やしてからの方がいいな・・・"
                },
                { 2 }, { "こっちはＤＡＮＣＥをしているぜ！", "俺達も行ってみるか？" },
                { 0 }, { "そうこなくちゃ！じゃ行ってみるか！" }, { 3 }
            },
            {
                {
                    "半端な車でＥＶＥＮＴに出場したら",
                    "ヤバイことになるぜ！止めておこう・・・"
                },
                { 2 }, { "ここは度胸だ！", "スラムの連中をびびらせてやるか！" }, { 0 },
                { "そうこなくちゃ！", "派手に暴れてやろうぜ！" }, { 3 }
            },
            {
                { "不可メッセージ" }, { 0 }, { "オイ！マッチョマンショーだぜ！" }, { 1 },
                { "セクシーな男はたまらんねー！", "俺達も見に行こうぜ！" }, { 3 }
            }
        }
    },
    {
        {
            "スラムで俺達が認められたなんてサイコーだぜ！",
            "とうとうここまできたな！",
            "ここが究極のラスベガス　スーパーショウだ！",
            "優勝するとサウスキングの称号を得ることになる！",
            "俺達ならきっとやれるぜ！", "いってみるか！"
        },
        { 1, 0, 3 },
        {
            "ここがラスベガス！ゴージャスでリッチな街だ！",
            "俺達ローライダーには最高の場所だぜ！"
        },
        { 0 },
        {
            "ブラザー！", "さすがベガスの会場だな！",
            "俺達がここまでこれるとは思わなかったよ！",
            "ブラザーの絶妙なスイッチングのおかげだ！", "そうだ！",
            "ローライダーにはトラック部門もあるんぜ！",
            "もしかして、俺のＤ２１でもブラザーの",
            "スイッチングなら勝てるんじゃないのか？",
            "俺はタイミングヘタヘタだけど",
            "ブラザーならきっと上手くやれると思うぜ！",
            "この車もせっかくカスタムしたのに", "大会に出たことないしな！",
            "よし！このＤ２１を使って", "トラック部門の大会にでてくれよ！",
            "トラックにはトラックの世界があるから", "それも極めてみせようぜ！"
        },
        { 1, 1, 3, 0, 2, 0, 0, 3 },
        {
            "やったな！", "俺達もついにＳＴＲＥＥＴキングの仲間入りだぜ！",
            "認められた証として、歴代ローライダー達の",
            "ミューラルペイント情報をもらったぜ！",
            "早速、ＳＨＯＰに行ってみようぜ！"
        },
        { 1 },
        {
            "せっかくのベガスだ。ＥＶＥＮＴに出るなら",
            "もっと他を見てからにしようぜ！"
        },
        { 0 },
        {
            {
                { "不可メッセージ" }, { 0 },
                { "このＳＴＲＥＥＴで俺達の技を見せ付けるか！" }, { 0 },
                { "そうこなくちゃ！じゃ行ってみるか！" }, { 3 }
            },
            {
                { "不可メッセージ" }, { 0 },
                { "さすが究極のエリアだ！", "俺達も負けずに行くか！" }, { 0 },
                { "そうこなくちゃ！じゃ行ってみるか！" }, { 3 }
            },
            {
                { "不可メッセージ" }, { 0 },
                { "こっちはＤＡＮＣＥしているぜ！", "みんな超ド派手だぜ！" }, { 0 },
                { "そうこなくちゃ！じゃ行ってみるか！" }, { 3 }
            },
            {
                {
                    "究極のＥＶＥＮＴ会場だ！",
                    "もう少しファンを集めてから行ってみよう。"
                },
                { 2 }, { "よし！俺達もＥＶＥＮＴに出てみるか！" }, { 0 },
                { "サウスキングの座はもらうぜ！" }, { 3 }
            },
            {
                { "不可メッセージ" }, { 0 },
                { "オイ！", "本場ベガスのホットレッグスショーだぜ！" }, { 1 },
                { "俺達キングにふさわしいショーだ！", "さあ！見に行こうぜ！" }, { 3 }
            }
        }
    }
};
char *gldenClerMsg[64] = {
    "やったな！俺たちが優勝したんだ！", "俺たちが頂点に立ったんだぜ！",
    "本当に最高だぜ！", "ここまで来れたのもブラザーのおかげだ！",
    "俺たちはサウスキングの称号を得ただけじゃない！",
    "最高の親友という称号をもらったんだ！",
    "今日は俺たちにとって特別な日になるぜ！",
    "最高の称号と最高の相棒で今日も流しに行くか！"
};
int gldEnd_bobFace[] = { 0, 1, 3, 1, 1 };
int gIsGoldenGamClear = 0;
static int place_mode = 0;
int areaIconAlpha[6] = { 64, 64, 64, 64, 64, 64 };
int areaMap_tbl[] = { 0, 1, 2, 3, 4, 5 };
int stage_tbl[] = { 0, 1, 2, 3, 4, 5 };
int stageMap_tbl[] = { kFN_MPIC_AREA1_P64, kFN_MPIC_AREA1_P64, kFN_MPIC_AREA2_P64, kFN_MPIC_AREA3_P64, kFN_MPIC_AREA4_P64, kFN_MPIC_AREA5_P64 };
StTexture tAreaMapTitle = { 0, 0, 192, 40, 64, 1 };
StTexture tAreaMap = { 0, 0, 511, 511, 64, 2 };
StTexture tAreaMapMsg = { 0, 0, 512, 128, 64, 0 };
StTexture tAreaName[] = {
    { 0, 51, 167, 31, 64, 1 },
    { 0, 51, 167, 31, 64, 1 },
    { 192, 23, 200, 28, 64, 1 },
    { 192, 0, 233, 23, 64, 1 },
    { 167, 52, 169, 31, 64, 1 },
    { 336, 51, 168, 31, 64, 1 }
};
StTexture tAreaIcon[] = {
    { 88, 82, 88, 78, 64, 1 },
    { 88, 82, 88, 78, 64, 1 },
    { 176, 82, 88, 78, 64, 1 },
    { 0, 82, 88, 78, 64, 1 },
    { 264, 82, 88, 78, 64, 1 },
    { 352, 82, 88, 78, 64, 1 }
};
StTexture tClearCup = { 426, 0, 48, 52, 64, 1 };
StTexture tStageMap[6] = {
    { 0, 0, 367, 207, 70, 0 },
    { 0, 0, 367, 207, 70, 0 },
    { 0, 0, 367, 207, 70, 0 },
    { 0, 0, 367, 207, 70, 0 },
    { 0, 0, 367, 207, 70, 0 },
    { 0, 0, 367, 207, 70, 0 }
};
StTexture tTrayningIcon[2] = {
    { 0, 472, 90, 23, 64, 1 },
    { 0, 495, 63, 17, 64, 1 }
};
StTexture tStageIcon[6][5][2] = {
    {
        {
            { 100, 208, 100, 92, 70, 0 },
            { 100, 300, 100, 80, 70, 0 }
        },
        {
            { 400, 208, 98, 92, 70, 0 },
            { 400, 300, 100, 80, 70, 0 }
        },
        {
            { 200, 208, 100, 92, 70, 0 },
            { 200, 300, 100, 80, 70, 0 }
        },
        {
            { 300, 208, 100, 92, 70, 0 },
            { 300, 300, 100, 80, 70, 0 }
        },
        {
            { 0, 208, 100, 92, 70, 0 },
            { 0, 300, 100, 80, 70, 0 }
        }
    },
    {
        {
            { 100, 208, 100, 92, 70, 0 },
            { 100, 300, 100, 80, 70, 0 }
        },
        {
            { 400, 208, 98, 92, 70, 0 },
            { 400, 300, 100, 80, 70, 0 }
        },
        {
            { 200, 208, 100, 92, 70, 0 },
            { 200, 300, 100, 80, 70, 0 }
        },
        {
            { 300, 208, 100, 92, 70, 0 },
            { 300, 300, 100, 80, 70, 0 }
        },
        {
            { 0, 208, 100, 92, 70, 0 },
            { 0, 300, 100, 80, 70, 0 }
        }
    },
    {
        {
            { 100, 208, 100, 92, 70, 0 },
            { 100, 300, 100, 80, 70, 0 }
        },
        {
            { 400, 208, 100, 92, 70, 0 },
            { 400, 300, 100, 80, 70, 0 }
        },
        {
            { 200, 208, 100, 92, 70, 0 },
            { 200, 300, 100, 80, 70, 0 }
        },
        {
            { 300, 208, 100, 92, 70, 0 },
            { 300, 300, 100, 80, 70, 0 }
        },
        {
            { 0, 208, 100, 92, 70, 0 },
            { 0, 300, 100, 80, 70, 0 }
        }
    },
    {
        {
            { 100, 208, 98, 92, 70, 0 },
            { 100, 300, 100, 80, 70, 0 }
        },
        {
            { 400, 208, 100, 92, 70, 0 },
            { 400, 300, 100, 80, 70, 0 }
        },
        {
            { 200, 208, 100, 92, 70, 0 },
            { 200, 300, 100, 80, 70, 0 }
        },
        {
            { 300, 208, 100, 92, 70, 0 },
            { 300, 300, 100, 80, 70, 0 }
        },
        {
            { 0, 208, 100, 92, 70, 0 },
            { 0, 300, 100, 80, 70, 0 }
        }
    },
    {
        {
            { 100, 208, 100, 92, 70, 0 },
            { 100, 300, 100, 80, 70, 0 }
        },
        {
            { 400, 208, 100, 92, 70, 0 },
            { 400, 300, 100, 80, 70, 0 }
        },
        {
            { 200, 208, 100, 92, 70, 0 },
            { 200, 300, 100, 80, 70, 0 }
        },
        {
            { 300, 208, 100, 92, 70, 0 },
            { 300, 300, 100, 80, 70, 0 }
        },
        {
            { 0, 208, 100, 92, 70, 0 },
            { 0, 300, 100, 80, 70, 0 }
        }
    },
    {
        {
            { 100, 208, 100, 92, 70, 0 },
            { 100, 300, 100, 80, 70, 0 }
        },
        {
            { 400, 208, 100, 92, 70, 0 },
            { 400, 300, 100, 80, 70, 0 }
        },
        {
            { 200, 208, 100, 92, 70, 0 },
            { 200, 300, 100, 80, 70, 0 }
        },
        {
            { 300, 208, 100, 92, 70, 0 },
            { 300, 300, 100, 80, 70, 0 }
        },
        {
            { 0, 208, 100, 92, 70, 0 },
            { 0, 300, 100, 80, 70, 0 }
        }
    }
};
StTexture tBobFace[4] = {
    { 120, 299, 128, 173, 64, 1 },
    { 0, 299, 120, 173, 64, 1 },
    { 248, 299, 120, 173, 64, 1 },
    { 368, 299, 133, 173, 64, 1 }
};
StPoint tCeilMask_pos = { -256, -112, 512, 40 };
StPoint tAreaMapTitle_pos = { -256, -110, 192, 40 };
StPoint tAreaMap_pos = { -256, -112, 511, 511 };
StPoint tAreaName_pos[] = {
    { 0, -105, 167, 31 },
    { 0, -105, 167, 31 },
    { 0, -105, 200, 28 },
    { 0, -105, 233, 23 },
    { 0, -105, 169, 31 },
    { 0, -105, 168, 31 }
};
StPoint tMsg_pos = { -256, 70, 511, 128 };
StPoint tAreaIcon_pos[] = {
    { 380, 446, 88, 78 },
    { 380, 446, 88, 78 },
    { 292, 390, 88, 78 },
    { 100, 180, 88, 78 },
    { 350, 338, 88, 78 },
    { 454, 270, 88, 78 }
};
StPoint tStageMap_pos = { 0, 0, 367, 207 };
StPoint tTrayning_pos[2] = {
    { 0, 0, 90, 23 },
    { 0, 0, 63, 17 }
};
StPoint tClearCup_pos = { 0, 0, 48, 52 };
StPoint tStage_pos[6][5] = {
    {
        { -75, -30, 100, 92 },
        { 144, -31, 100, 92 },
        { 0, 0, 100, 92 },
        { 0, 0, 100, 92 },
        { 0, 0, 100, 92 }
    },
    {
        { -75, -30, 100, 92 },
        { 144, -31, 100, 92 },
        { -103, 28, 100, 92 },
        { 0, 12, 100, 92 },
        { 120, 25, 100, 92 }
    },
    {
        { 122, -38, 100, 92 },
        { -61, 15, 100, 92 },
        { -122, -26, 100, 92 },
        { 108, 28, 100, 92 },
        { 11, 1, 100, 92 }
    },
    {
        { 149, -13, 100, 92 },
        { 4, 8, 100, 92 },
        { 55, -21, 100, 92 },
        { -121, -14, 100, 92 },
        { -75, 29, 100, 92 }
    },
    {
        { -5, 27, 100, 92 },
        { 145, 8, 100, 92 },
        { -110, -3, 100, 92 },
        { -22, -29, 100, 92 },
        { 85, 34, 100, 92 }
    },
    {
        { -104, -31, 100, 92 },
        { 140, 26, 100, 92 },
        { 3, 3, 100, 92 },
        { -121, 30, 100, 92 },
        { 122, -32, 100, 92 }
    }
};
StPoint tBobFace_pos[] = {
    { -265, 26, 128, 173 },
    { -265, 26, 120, 173 },
    { -265, 26, 120, 173 },
    { -265, 26, 133, 173 }
};
void (*areaMap_JmpTbl[])() = {
    areaMap_set, cmn_fadein_wait, areaMap_fstMsg, areaMap_areaPlaceIn, areaMap_areaSelPad, areaMap_stagePlaceIn,
    areaMap_stagePlaceOut, areaMap_addPartsMsg, areaMap_stageSelPad, areaMap_sally, areaMap_end, cmn_fadeout_wait,
    areaMap_areaPlaceIn, goldenClear_stagePlaceIn, areamap_GoldenClearMsg, areamap_GoldenClearFade_wait
};
int goldenGameJmpTbl[] = { kMD_GOLDEN_STREET, kMD_GOLDEN_HOP, kMD_GOLDEN_DANCE, kMD_GOLDEN_EVENT, kMD_BODYSHOW };
int isReturnHome;
int stageSel;
int areaSel;
int msgCnt;
int isMsgLoop;
int stageFileNb;
int stageMapMove_x;
int stageMapMove_y;
int iconAngle;
int isStageDisp;
int isSally;
int areaMap_scrllY;
int max_stage_num;
int max_area_num;
int min_area_num;
int areaMap_fade;
int areaMap_progMsg;
StNbReadImage stageImage;
StPoint tAnimStageIcon;
StPoint tAnimAreaIcon;
StPermission tPerm[6];
static float stageMap_rag;
static int stageMap_leng;
static int leng_dec;
static int ww_dec;
static int hh_dec;

/*
================
animIcon_init

the icons of the map stand still
================
*/
void animIcon_init(void)
{
    memset(&tAnimStageIcon, 0, sizeof(tAnimStageIcon));
    memset(&tAnimAreaIcon, 0, sizeof(tAnimAreaIcon));
}

/*
================
animIcon_Calc

The icon that is chosen breathes, and while an area is being chosen its icon grows and lights up as the others shrink and darken
================
*/
void animIcon_Calc(void)
{
    int ii;

    iconAngle += 3;
    iconAngle %= 360;
    tAnimStageIcon.xx = sinf(iconAngle * PI / 180.0f) * 3.0f;
    tAnimStageIcon.ww = sinf(iconAngle * PI / 180.0f) * 6.0f;
    tAnimStageIcon.yy = sinf(iconAngle * PI / 180.0f) * 3.0f;
    tAnimStageIcon.hh = sinf(iconAngle * PI / 180.0f) * 6.0f;

    for (ii = min_area_num; ii < max_area_num; ii++) {
        if (areaMap_progMsg == 2) {
            if (ii == areaSel) {
                tAreaIcon_pos[ii].ww++;
                if (tAreaIcon_pos[ii].ww > 78) {
                    tAreaIcon_pos[ii].ww = 78;
                }
                tAreaIcon_pos[ii].hh++;
                if (tAreaIcon_pos[ii].hh > 88) {
                    tAreaIcon_pos[ii].hh = 88;
                }
                areaIconAlpha[ii]++;
                if (areaIconAlpha[ii] > 128) {
                    areaIconAlpha[ii] = 128;
                }
            } else {
                tAreaIcon_pos[ii].ww--;
                if (tAreaIcon_pos[ii].ww < 65) {
                    tAreaIcon_pos[ii].ww = 65;
                }
                tAreaIcon_pos[ii].hh--;
                if (tAreaIcon_pos[ii].hh < 73) {
                    tAreaIcon_pos[ii].hh = 73;
                }
                areaIconAlpha[ii]--;
                if (areaIconAlpha[ii] < 64) {
                    areaIconAlpha[ii] = 64;
                }
            }
        }
        if (areaMap_progMsg == 2 && ii == areaSel) {
            tAnimAreaIcon.yy = sinf(iconAngle * PI / 180.0f) * 3.0f;
        }
    }
}

/*
================
areaMap_init

Finds out which areas and stages are open, and begins at the area that was chosen last or at one that has a new message
================
*/
void areaMap_init(void)
{
    int ii;

    tTitleSaveGame.select_stage = 0;
    min_area_num = 0;
    max_area_num = 1;
    max_stage_num = 0;
    msgCnt = 0;
    isMsgLoop = 0;
    isSally = 0;
    stageSel = 0;
    areaSel = tTitleSaveGame.select_area;
    areaMap_fade = 128;
    areaMap_scrllY = 0;
    iconAngle = 0;
    isStageDisp = 0;
    areaMap_progMsg = 1;
    tCeilMask_pos.hh = 0;
    stageFileNb = -1;
    isReturnHome = 0;
    nbReadImage_init(&stageImage);
    animIcon_init();
    Permission_Check();
    max_area_num = getMaxAreaSel();
    min_area_num = getMinAreaSel();
    areaSel = tTitleSaveGame.select_area;
    if (areaSel > max_area_num) {
        areaSel = max_area_num - 1;
    }
    if (areaSel < min_area_num) {
        areaSel = min_area_num;
    }
    for (ii = 0; ii < max_area_num; ii++) {
        if (tPerm[ii].msg_mode == 0) {
            areaIconAlpha[ii] = 128;
            areaSel = ii;
        } else {
            areaIconAlpha[ii] = 64;
        }
    }
    max_stage_num = getStageSel(areaSel);
    stageSel = tTitleSaveGame.select_stage;
    tAreaMap_pos.yy = getAreaMapScrollPos(areaSel);
    areaMap_scrllY = tAreaMap_pos.yy;
    for (ii = 0; ii < max_area_num; ii++) {
        tAreaIcon_pos[ii].ww = 0;
        tAreaIcon_pos[ii].hh = 0;
    }
    tAreaName_pos[areaSel].xx = 256;
}

/*
================
areaMap_set

Has the picture of the stages read. After the last victory the map only shows the last area, for the friend's speech.
================
*/
void areaMap_set(void)
{
    if (gIsGoldenGamClear) {
        stageSel = 3;
        areaSel = GT_RESOURCE_AREA_RADICAL;
        place_mode = 0;
        readStageImage(GT_RESOURCE_AREA_RADICAL);
        tOrder.sub_mode = kGoldenClear_AreaPlaceIn;
        areaMap_progMsg = 0;
    } else {
        readStageImage(areaSel);
        tOrder.sub_mode++;
    }
}

/*
================
readStageImage

Reads the picture with the stages of the area that is chosen, unless it is there or another one is still being read. area_nb isn't used
================
*/
void readStageImage(int area_nb)
{
    if (stageFileNb != areaSel) {
        if (stageImage.progress == 3 || stageImage.progress == 0) {
            stageFileNb = areaSel;
            nbReadImage_destroy(&stageImage);
            nbReadImage_readToSg(&stageImage, stageMap_tbl[stageFileNb], 70, 0, 0);
        }
    }
}

/*
================
areaMap_fstMsg

what the friend says when an area is entered for the first time
================
*/
void areaMap_fstMsg(void)
{
    if (tPerm[areaSel].msg_mode != 0) {
        areaMap_progMsg = 0;
        tOrder.sub_mode++;
    } else if (enter_wait(220, 95, trg1)) {
        if (isMsgLoop) {
            msgCnt += 2;
        } else {
            isMsgLoop = 0;
            msgCnt = 0;
            areaMap_progMsg = 0;
            tTitleSaveGame.stagemap_status[areaSel].fst_msg = 1;
            tOrder.sub_mode++;
        }
    }
}

/*
================
areaMap_areaPlaceIn

The dark strip comes down, then the icons of the areas grow and the name of the one that is chosen slides in
================
*/
void areaMap_areaPlaceIn(void)
{
    int ii;

    switch (place_mode) {
    case 0:
        tCeilMask_pos.hh += 5;
        if (tCeilMask_pos.hh > 50) {
            tCeilMask_pos.hh = 50;
            place_mode = 1;
        }
        break;
    case 1:
        for (ii = 0; ii < max_area_num; ii++) {
            tAreaIcon_pos[ii].ww += 7;
            tAreaIcon_pos[ii].hh += 7;
            if (ii == areaSel) {
                if (tAreaIcon_pos[ii].ww > 78) {
                    tAreaIcon_pos[ii].ww = 78;
                }
                if (tAreaIcon_pos[ii].hh > 88) {
                    tAreaIcon_pos[ii].hh = 88;
                }
            } else {
                if (tAreaIcon_pos[ii].ww > 65) {
                    tAreaIcon_pos[ii].ww = 65;
                }
                if (tAreaIcon_pos[ii].hh > 73) {
                    tAreaIcon_pos[ii].hh = 73;
                }
            }
        }
        tAreaName_pos[areaSel].xx -= 20;
        if (tAreaName_pos[areaSel].xx < 0) {
            tAreaName_pos[areaSel].xx = 0;
        }
        if (tAreaIcon_pos[areaSel].ww == 78 && tAreaIcon_pos[areaSel].hh == 88 && tAreaName_pos[areaSel].xx == 0) {
            place_mode++;
        }
        break;
    case 2:
        place_mode = 0;
        tOrder.sub_mode++;
        break;
    }
}

/*
================
areaMap_areaSelPad

Left and right choose the area, as soon as the picture of its stages has been read; one button goes on to the stages, another one home
================
*/
void areaMap_areaSelPad(void)
{
    areaMap_progMsg = 2;
    if (snap_shot() == 0) {
        areaSel = Pad_selLR(trg1, areaSel, min_area_num, max_area_num - 1);
        if (trg1 & (SCE_PADLright | SCE_PADLleft)) {
            PlaySndVOICE(0x3F01);
        }
        areaMap_scrllY = getAreaMapScrollPos(areaSel);
        if (stageFileNb != areaSel) {
            if (stageImage.progress == 3 || stageImage.progress == 0) {
                stageFileNb = areaSel;
                nbReadImage_destroy(&stageImage);
                nbReadImage_readToSg(&stageImage, stageMap_tbl[stageFileNb], 70, 0, 0);
            }
            return;
        }
        if (stageImage.progress == 3) {
            if (trg1 & (SCE_PADRright | SCE_PADRdown)) {
                PlaySndVOICE(0x3F00);
                stageSel = 0;
                max_stage_num = getStageSel(areaSel);
                tOrder.sub_mode++;
                tTitleSaveGame.select_area = areaMap_tbl[areaSel];
            } else if (trg1 & (SCE_PADRup | SCE_PADRleft)) {
                PlaySndVOICE(0x3F00);
                isReturnHome = 1;
                tOrder.sub_mode = kAreaMap_end;
            }
        }
    }
}

/*
================
areaMap_stagePlaceIn

The picture with the stages flies out of the icon of its area to the middle and grows, then the icons of the stages grow on it
================
*/
void areaMap_stagePlaceIn(void)
{
    int xx;
    int yy;    // our name
    int ii;

    switch (place_mode) {
    case 0:
        xx = tAreaMap_pos.xx + tAreaIcon_pos[areaSel].xx;
        yy = tAreaMap_pos.yy + tAreaIcon_pos[areaSel].yy / 2;
        stageMap_rag = atan2(yy, xx);
        stageMap_leng = sqrt(pow(xx, 2.0) + pow(yy, 2.0));
        areaMap_progMsg = 0;
        for (ii = 0; ii < max_stage_num; ii++) {
            tStage_pos[areaSel][ii].ww = 0;
            tStage_pos[areaSel][ii].hh = 0;
        }
        for (ii = 0; ii < 2; ii++) {
            tTrayning_pos[ii].ww = 0;
            tTrayning_pos[ii].hh = 0;
        }
        tClearCup_pos.ww = 0;
        tClearCup_pos.hh = 0;
        leng_dec = stageMap_leng / 10;
        ww_dec = 36;
        hh_dec = 20;
        isStageDisp = 1;
        tStageMap_pos.ww = 0;
        tStageMap_pos.hh = 0;
        place_mode++;
        // fall through
    case 1:
        stageMap_leng -= leng_dec;
        if (stageMap_leng < 0) {
            stageMap_leng = 0;
        }
        tStageMap_pos.xx = stageMap_leng * cosf(stageMap_rag);
        tStageMap_pos.yy = stageMap_leng * sinf(stageMap_rag);
        areaMap_fade -= 10;
        if (areaMap_fade < 64) {
            areaMap_fade = 64;
        }
        tStageMap_pos.ww += ww_dec;
        if (tStageMap_pos.ww > 367) {
            tStageMap_pos.ww = 367;
        }
        tStageMap_pos.hh += hh_dec;
        if (tStageMap_pos.hh > 207) {
            tStageMap_pos.hh = 207;
        }
        if (tStageMap_pos.ww == 367 && tStageMap_pos.hh == 207 && tStageMap_pos.xx == 0 && tStageMap_pos.yy == 0) {
            place_mode++;
        }
        break;
    case 2:
        for (ii = 0; ii < max_stage_num; ii++) {
            tStage_pos[areaSel][ii].ww += 10;
            tStage_pos[areaSel][ii].hh += 10;
            if (tStage_pos[areaSel][ii].ww > 100) {
                tStage_pos[areaSel][ii].ww = 100;
            }
            if (tStage_pos[areaSel][ii].hh > 92) {
                tStage_pos[areaSel][ii].hh = 92;
            }
        }
        tTrayning_pos[0].ww += 10;
        if (tTrayning_pos[0].ww > 90) {
            tTrayning_pos[0].ww = 90;
        }
        tTrayning_pos[0].hh += 2;
        if (tTrayning_pos[0].hh > 23) {
            tTrayning_pos[0].hh = 23;
        }
        tTrayning_pos[1].ww += 63;
        if (tTrayning_pos[1].ww > 63) {
            tTrayning_pos[1].ww = 63;
        }
        tTrayning_pos[1].hh += 2;
        if (tTrayning_pos[1].hh > 17) {
            tTrayning_pos[1].hh = 17;
        }
        tClearCup_pos.ww += 6;
        if (tClearCup_pos.ww > 48) {
            tClearCup_pos.ww = 48;
        }
        tClearCup_pos.hh += 6;
        if (tClearCup_pos.hh > 52) {
            tClearCup_pos.hh = 52;
        }
        if (tStage_pos[areaSel][0].ww == 100 && tStage_pos[areaSel][0].hh == 92) {
            place_mode = 0;
            if (tTitleSaveGame.addParts[areaSel] != 1) {
                areaMap_progMsg = 4;
            } else {
                areaMap_progMsg = 3;
            }
            tOrder.sub_mode = kAreaMap_addPartsMsg;
        }
        break;
    }
}

/*
================
areaMap_stagePlaceOut

the way back: the icons shrink, and the picture flies back into the icon of its area
================
*/
void areaMap_stagePlaceOut(void)
{
    int xx;
    int yy;
    int ii;

    switch (place_mode) {
    case 0:
        xx = tAreaMap_pos.xx + tAreaIcon_pos[areaSel].xx;
        yy = tAreaMap_pos.yy + tAreaIcon_pos[areaSel].yy / 2;
        stageMap_rag = atan2(yy, xx);
        stageMap_leng = sqrt(pow(xx, 2.0) + pow(yy, 2.0));
        leng_dec = stageMap_leng / 10;
        ww_dec = tStageMap_pos.ww / 10;
        hh_dec = tStageMap_pos.hh / 10;
        place_mode++;
        break;
    case 1:
        for (ii = 0; ii < max_stage_num; ii++) {
            tStage_pos[areaSel][ii].ww -= 10;
            tStage_pos[areaSel][ii].hh -= 10;
            if (tStage_pos[areaSel][ii].ww < 0) {
                tStage_pos[areaSel][ii].ww = 0;
            }
            if (tStage_pos[areaSel][ii].hh < 0) {
                tStage_pos[areaSel][ii].hh = 0;
            }
        }
        for (ii = 0; ii < 2; ii++) {
            tTrayning_pos[ii].ww -= 10;
            if (tTrayning_pos[ii].ww < 0) {
                tTrayning_pos[ii].ww = 0;
            }
            tTrayning_pos[ii].hh -= 2;
            if (tTrayning_pos[ii].hh < 0) {
                tTrayning_pos[ii].hh = 0;
            }
        }
        tClearCup_pos.ww -= 6;
        if (tClearCup_pos.ww < 0) {
            tClearCup_pos.ww = 0;
        }
        tClearCup_pos.hh -= 6;
        if (tClearCup_pos.hh < 0) {
            tClearCup_pos.hh = 0;
        }
        if (tStage_pos[areaSel][0].ww == 0 && tStage_pos[areaSel][0].hh == 0) {
            place_mode++;
        }
        break;
    case 2:
        xx = tAreaMap_pos.xx + tAreaIcon_pos[areaSel].xx;
        yy = tAreaMap_pos.yy + tAreaIcon_pos[areaSel].yy / 2;
        tStageMap_pos.xx = xx - stageMap_leng * cosf(stageMap_rag);
        tStageMap_pos.yy = yy - stageMap_leng * sinf(stageMap_rag);
        stageMap_leng -= leng_dec;
        if (stageMap_leng < 0) {
            stageMap_leng = 0;
        }
        areaMap_fade += 10;
        if (areaMap_fade > 128) {
            areaMap_fade = 128;
        }
        tStageMap_pos.ww -= ww_dec;
        if (tStageMap_pos.ww < 0) {
            tStageMap_pos.ww = 0;
        }
        tStageMap_pos.hh -= hh_dec;
        if (tStageMap_pos.hh < 0) {
            tStageMap_pos.hh = 0;
        }
        if (tStageMap_pos.ww == 0 && tStageMap_pos.hh == 0 && stageMap_leng == 0) {
            isStageDisp = 0;
            place_mode = 0;
            tOrder.sub_mode = kAreaMap_areaSelPad;
        }
        break;
    }
}

/*
================
areaMap_addPartsMsg

If the last victory has brought new parts for the car, the friend tells it here
================
*/
void areaMap_addPartsMsg(void)
{
    if (tTitleSaveGame.addParts[areaSel] != 1) {
        areaMap_progMsg = 4;
        tOrder.sub_mode = kAreaMap_stageSelPad;
    } else {
        areaMap_progMsg = 3;
        if (enter_wait(220, 95, trg1)) {
            if (isMsgLoop) {
                msgCnt += 2;
            } else {
                isMsgLoop = 0;
                msgCnt = 0;
                areaMap_progMsg = 4;
                tOrder.sub_mode = kAreaMap_stageSelPad;
            }
        }
    }
}

/*
================
areaMap_stageSelPad

Left and right choose the stage. One that isn't open yet only answers with a sound.
================
*/
void areaMap_stageSelPad(void)
{
    if (snap_shot()) {
        return;
    }
    stageSel = Pad_selLR(trg1, stageSel, 0, max_stage_num - 1);
    if (trg1 & (SCE_PADLright | SCE_PADLleft)) {
        PlaySndVOICE(0x3F01);
    }
    if (trg1 & (SCE_PADRright | SCE_PADRdown)) {
        if (*(tPerm[areaSel].stageMsg_mode + stageSel) != 1) {
            PlaySndVOICE(0x3F06);
        } else {
            BobEvent_Check();
            if (tTitleSaveGame.bobEvent[areaSel] == 1) {
                PlaySndVOICE(0x3F08);
            } else {
                PlaySndVOICE(0x3F00);
            }
            areaMap_progMsg = 5;
            tTitleSaveGame.select_stage = stage_tbl[stageSel];
            tOrder.sub_mode++;
        }
    } else if (trg1 & (SCE_PADRup | SCE_PADRleft)) {
        areaMap_progMsg = 2;
        PlaySndVOICE(0x3F00);
        tOrder.sub_mode = kAreaMap_stagePlaceOut;
    }
}

/*
================
areaMap_sally

The friend's words before the start; triangle or square go back to the stages
================
*/
void areaMap_sally(void)
{
    if (trg1 & (SCE_PADRup | SCE_PADRleft)) {
        PlaySndVOICE(0x3F00);
        if (tTitleSaveGame.bobEvent[areaSel] == 1) {
            tTitleSaveGame.bobEvent[areaSel] = 0;
        }
        areaMap_progMsg = 4;
        isMsgLoop = 0;
        msgCnt = 0;
        tOrder.sub_mode--;
    } else if (enter_wait(220, 95, trg1)) {
        if (isMsgLoop) {
            msgCnt += 2;
        } else {
            isMsgLoop = 0;
            tOrder.sub_mode++;
        }
    }
}

/*
================
areaMap_end

home, to the body show, or to the game of the stage that was chosen
================
*/
void areaMap_end(void)
{
    tTitleSaveGame.select_stage = stage_tbl[stageSel];
    tTitleSaveGame.select_area = areaMap_tbl[areaSel];
    if (isReturnHome) {
        if (tTitleSaveGame.bobEvent[areaSel] == 1) {
            tTitleSaveGame.bobEvent[areaSel] = 0;
        }
        cmn_fadeOut_submode(tOrder.sub_mode + 1, kMD_HOME);
        return;
    }
    if (stageSel == 4) {
        cmn_fadeOut_submode(tOrder.sub_mode + 1, kMD_BODYSHOW);
        return;
    }
    setGoldenFirstGameData();
    if (isReturnHome == 0) {
        if (areaSel == GT_RESOUTCE_AREA_TRANING) {
            tTitleSaveGame.training_flag = 1;
        } else {
            tTitleSaveGame.training_flag = 0;
        }
        tTitleSaveGame.game_after_return = kMD_GOLDEN_RESULT;
        setFadeOutToLoading(goldenGameJmpTbl[stageSel]);
    }
}

/*
================
getStageSel

How many stages an area has. The body show, the last one, opens when the area is won.
================
*/
int getStageSel(int stage_map)
{
    int nb;    // our name

    if (stage_map == GT_RESOUTCE_AREA_TRANING) {
        return 2;
    }
    if (tTitleSaveGame.stagemap_status[stage_map].all_clear) {
        nb = 5;
    } else {
        nb = 4;
    }
    return nb;
}

/*
================
getMaxAreaSel

how many areas are open: one more than have been won
================
*/
int getMaxAreaSel(void)
{
    int ii;
    int maxAreaSel;

    maxAreaSel = 1;
    for (ii = 0; ii < GT_RESOURCE_AREA_MAX; ii++) {
        if (tTitleSaveGame.stagemap_status[ii].all_clear == 1) {
            maxAreaSel++;
        }
    }
    if (maxAreaSel >= GT_RESOURCE_AREA_MAX) {
        maxAreaSel = GT_RESOURCE_AREA_MAX;
    }
    return maxAreaSel;
}

/*
================
getMinAreaSel

the first area that can be chosen: the training is left out once it is done
================
*/
int getMinAreaSel(void)
{
    return tTitleSaveGame.stagemap_status[GT_RESOUTCE_AREA_TRANING].all_clear == 1 ? 1 : 0;
}

/*
================
areaMap_stageDisp

the picture with the stages of an area, their icons, and a cup on those that have been won
================
*/
void areaMap_stageDisp(int area_nb, int stage_nb)
{
    int ii;
    int nb;
    StSprite *ptSprit;
    StTexture *ptTexStage;
    int xx;
    int yy;
    int ww;
    int hh;

    xx = tStageMap_pos.xx - tStageMap_pos.ww / 2;
    yy = tStageMap_pos.yy - tStageMap_pos.hh / 4;
    ptSprit = CmnSprt_get();
    Sprite_initEz(ptSprit, tStageMap[area_nb].pic_group, tStageMap[area_nb].pic, 1);
    Sprite_setUV(ptSprit, tStageMap[area_nb].xx, tStageMap[area_nb].yy, tStageMap[area_nb].xx + tStageMap[area_nb].ww,
            tStageMap[area_nb].yy + tStageMap[area_nb].hh);
    Sprite_setRect(ptSprit, xx, yy, tStageMap_pos.ww, tStageMap_pos.hh);
    Sprite_setZ(ptSprit, 300000);
    Sprite_entry(ptSprit);

    for (ii = 0; ii < max_stage_num; ii++) {
        xx = tStage_pos[area_nb][ii].xx - tStage_pos[area_nb][ii].ww / 2;
        yy = tStage_pos[area_nb][ii].yy - tStage_pos[area_nb][ii].hh / 4;
        ww = tStage_pos[area_nb][ii].ww;
        hh = tStage_pos[area_nb][ii].hh;
        if (ii == stage_nb) {
            nb = 0;
            xx -= tAnimStageIcon.xx;
            ww += tAnimStageIcon.ww;
            yy -= tAnimStageIcon.yy;
            hh += tAnimStageIcon.hh;
        } else {
            nb = 1;
        }
        ptTexStage = &tStageIcon[area_nb][ii][nb];
        ptSprit = CmnSprt_get();
        Sprite_initEz(ptSprit, ptTexStage->pic_group, ptTexStage->pic, 1);
        Sprite_setUV(ptSprit, ptTexStage->xx, ptTexStage->yy, ptTexStage->xx + ptTexStage->ww - 1, ptTexStage->yy + ptTexStage->hh - 1);
        Sprite_setRect(ptSprit, xx, yy, ww, hh);
        Sprite_setZ(ptSprit, 300100);
        Sprite_entry(ptSprit);

        if (area_nb == GT_RESOUTCE_AREA_TRANING) {
            xx = tStage_pos[area_nb][ii].xx - tTrayning_pos[nb].ww / 2;
            yy = tStage_pos[area_nb][ii].yy - tTrayning_pos[nb].hh / 4;
            ww = tTrayning_pos[nb].ww;
            hh = tTrayning_pos[nb].hh;
            if (ii == stage_nb) {
                xx -= tAnimStageIcon.xx;
                ww += tAnimStageIcon.ww;
                yy -= tAnimStageIcon.yy;
                hh += tAnimStageIcon.hh;
            }
            ptSprit = CmnSprt_get();
            Sprite_initEz(ptSprit, tTrayningIcon[nb].pic_group, tTrayningIcon[nb].pic, 1);
            Sprite_setUV(ptSprit, tTrayningIcon[nb].xx, tTrayningIcon[nb].yy, tTrayningIcon[nb].xx + tTrayningIcon[nb].ww,
                    tTrayningIcon[nb].yy + tTrayningIcon[nb].hh);
            Sprite_setRect(ptSprit, xx, yy, ww, hh);
            Sprite_setZ(ptSprit, 300120);
            Sprite_entry(ptSprit);
        }

        if (StageClear_Check(area_nb, ii)) {
            xx = tStage_pos[area_nb][ii].xx - tClearCup_pos.ww / 2;
            yy = tStage_pos[area_nb][ii].yy - tClearCup_pos.hh / 4;
            ww = tClearCup_pos.ww;
            hh = tClearCup_pos.hh;
            if (ii == stage_nb) {
                xx -= tAnimStageIcon.xx;
                ww += tAnimStageIcon.ww;
                yy -= tAnimStageIcon.yy;
                hh += tAnimStageIcon.hh;
            }
            ptSprit = CmnSprt_get();
            Sprite_initEz(ptSprit, tClearCup.pic_group, tClearCup.pic, 1);
            Sprite_setUV(ptSprit, tClearCup.xx, tClearCup.yy, tClearCup.xx + tClearCup.ww, tClearCup.yy + tClearCup.hh);
            Sprite_setRect(ptSprit, xx, yy, ww, hh);
            Sprite_setZ(ptSprit, 300110);
            Sprite_entry(ptSprit);
        }
    }
}

/*
================
areaMap_disp

Draws the map, which scrolls to the area that is chosen, the friend with his words, and the icons of the areas
================
*/
void areaMap_disp(void)
{
    int face_id;
    StSprite *ptSprit;
    int xx;
    int yy;
    int ii;

    if (isStageDisp == 1) {
        max_stage_num = getStageSel(areaSel);
        areaMap_stageDisp(areaSel, stageSel);
    }

    ptSprit = CmnSprt_get();
    Sprite_initEz(ptSprit, tAreaMapMsg.pic_group, tAreaMapMsg.pic, 1);
    Sprite_setUV(ptSprit, tAreaMapMsg.xx, tAreaMapMsg.yy, tAreaMapMsg.xx + tAreaMapMsg.ww, tAreaMapMsg.yy + tAreaMapMsg.hh);
    Sprite_setRect(ptSprit, tCeilMask_pos.xx, tCeilMask_pos.yy, tCeilMask_pos.ww, tCeilMask_pos.hh);
    Sprite_setZ(ptSprit, 1000);
    Sprite_entry(ptSprit);

    if (areaMap_scrllY < tAreaMap_pos.yy) {
        tAreaMap_pos.yy -= 10;
        if (tAreaMap_pos.yy < areaMap_scrllY) {
            tAreaMap_pos.yy = areaMap_scrllY;
        }
    } else if (tAreaMap_pos.yy < areaMap_scrllY) {
        tAreaMap_pos.yy += 10;
        if (tAreaMap_pos.yy > areaMap_scrllY) {
            tAreaMap_pos.yy = areaMap_scrllY;
        }
    }
    ptSprit = CmnSprt_get();
    Sprite_initEz(ptSprit, tAreaMap.pic_group, tAreaMap.pic, 1);
    Sprite_setUV(ptSprit, tAreaMap.xx, tAreaMap.yy, tAreaMap.xx + tAreaMap.ww, tAreaMap.yy + tAreaMap.hh);
    Sprite_setRect(ptSprit, tAreaMap_pos.xx, tAreaMap_pos.yy, tAreaMap_pos.ww, tAreaMap_pos.hh);
    Sprite_setZ(ptSprit, 0);
    Sprite_setRGBA(ptSprit, areaMap_fade, areaMap_fade, areaMap_fade, areaMap_fade);
    Sprite_entry(ptSprit);

    ptSprit = CmnSprt_get();
    Sprite_initEz(ptSprit, tAreaMapMsg.pic_group, tAreaMapMsg.pic, 1);
    Sprite_setUV(ptSprit, tAreaMapMsg.xx, tAreaMapMsg.yy, tAreaMapMsg.xx + tAreaMapMsg.ww, tAreaMapMsg.yy + tAreaMapMsg.hh);
    Sprite_setRect(ptSprit, tMsg_pos.xx, tMsg_pos.yy, tMsg_pos.ww, tMsg_pos.hh);
    Sprite_setZ(ptSprit, 1000);
    Sprite_entry(ptSprit);
    massageArea_disp();

    ptSprit = CmnSprt_get();
    Sprite_initEz(ptSprit, tAreaMapTitle.pic_group, tAreaMapTitle.pic, 1);
    Sprite_setUV(ptSprit, tAreaMapTitle.xx, tAreaMapTitle.yy, tAreaMapTitle.xx + tAreaMapTitle.ww, tAreaMapTitle.yy + tAreaMapTitle.hh);
    Sprite_setRect(ptSprit, tAreaMapTitle_pos.xx, tAreaMapTitle_pos.yy, tAreaMapTitle_pos.ww, tAreaMapTitle_pos.hh);
    Sprite_setZ(ptSprit, 1100);
    Sprite_entry(ptSprit);

    ptSprit = CmnSprt_get();
    Sprite_initEz(ptSprit, tAreaName[areaSel].pic_group, tAreaName[areaSel].pic, 1);
    Sprite_setUV(ptSprit, tAreaName[areaSel].xx, tAreaName[areaSel].yy, tAreaName[areaSel].xx + tAreaName[areaSel].ww,
            tAreaName[areaSel].yy + tAreaName[areaSel].hh);
    Sprite_setRect(ptSprit, tAreaName_pos[areaSel].xx, tAreaName_pos[areaSel].yy, tAreaName_pos[areaSel].ww, tAreaName_pos[areaSel].hh);
    Sprite_setZ(ptSprit, 1100);
    Sprite_entry(ptSprit);

    face_id = getBobFaceID();
    ptSprit = CmnSprt_get();
    Sprite_initEz(ptSprit, tBobFace[face_id].pic_group, tBobFace[face_id].pic, 2);
    Sprite_setUV(ptSprit, tBobFace[face_id].xx, tBobFace[face_id].yy, tBobFace[face_id].xx + tBobFace[face_id].ww - 1,
            tBobFace[face_id].yy + tBobFace[face_id].hh - 1);
    Sprite_setRect(ptSprit, tBobFace_pos[face_id].xx, tBobFace_pos[face_id].yy, tBobFace_pos[face_id].ww, tBobFace_pos[face_id].hh);
    Sprite_setZ(ptSprit, 315000);
    Sprite_setAlpha(ptSprit, 63);
    Sprite_entryZSort(ptSprit);

    for (ii = min_area_num; ii < max_area_num; ii++) {
        xx = tAreaMap_pos.xx + tAreaIcon_pos[ii].xx - tAreaIcon_pos[ii].ww / 2;
        yy = tAreaMap_pos.yy + tAreaIcon_pos[ii].yy / 2 - tAreaIcon_pos[ii].hh / 4;
        if (areaMap_progMsg == 2 && ii == areaSel) {
            yy += tAnimAreaIcon.yy;
        }
        ptSprit = CmnSprt_get();
        Sprite_initEz(ptSprit, tAreaIcon[ii].pic_group, tAreaIcon[ii].pic, 1);
        Sprite_setUV(ptSprit, tAreaIcon[ii].xx, tAreaIcon[ii].yy, tAreaIcon[ii].xx + tAreaIcon[ii].ww - 1, tAreaIcon[ii].yy + tAreaIcon[ii].hh - 1);
        Sprite_setRect(ptSprit, xx, yy, tAreaIcon_pos[ii].ww, tAreaIcon_pos[ii].hh);
        Sprite_setRGBA(ptSprit, areaIconAlpha[ii], areaIconAlpha[ii], areaIconAlpha[ii], areaIconAlpha[ii]);
        Sprite_setZ(ptSprit, 500);
        Sprite_entry(ptSprit);
    }
    help_put2("Triger Left,Right ->Area Select", "Triger Up,Down ->Stage Select", "Decision");
}

/*
================
StageClear_Check

whether a stage has been won; the third and the fourth are looked up for the area that is chosen
================
*/
int StageClear_Check(int area_nb, int stage_nb)
{
    int stage_clear;

    stage_clear = 0;
    switch (stage_nb) {
    case 0:
        if (tTitleSaveGame.stagemap_status[area_nb].street_clear == 1) {
            stage_clear = 1;
        }
        break;
    case 1:
        if (tTitleSaveGame.stagemap_status[area_nb].hop_clear == 1) {
            stage_clear = 1;
        }
        break;
    case 2:
        if (tTitleSaveGame.stagemap_status[areaSel].dance_clear == 1) {
            stage_clear = 1;
        }
        break;
    case 3:
        if (tTitleSaveGame.stagemap_status[areaSel].event_clear == 1) {
            stage_clear = 1;
        }
        break;
    }
    return stage_clear;
}

/*
================
areaMap_mode

the map on which area and stage are chosen
================
*/
void areaMap_mode(void)
{
    int mode;

    mode = tOrder.main_mode;
    pDefaultGC->vu1_setting.specular_rate = 1.2f;
    FB_create(&pDefaultGC->fb, 0, SCE_GS_PSMCT32, SCE_GS_PSMZ24, 512, 224);
    Screen_init(&pDefaultGC->screen, pDefaultGC->fb.ww, pDefaultGC->fb.hh);
    SubModeWorkInit();
    Image_addPackedMPic(kFN_MPIC_AREAMAP_P64, 64, 0, 0);
    Framework_init(&pDefaultGC->fw, &pDefaultGC->fb, 1, 0);
    areaMap_init();
    OpenPlayWaitSndBGM(0x3F06);
    Framework_setup(&pDefaultGC->fw);
    while (mode == tOrder.main_mode) {
        GC_frameStart(pDefaultGC);
        GC_makeMatrix(pDefaultGC);
        CameraMakeViewClip(&pDefaultGC->camera, &pDefaultGC->view_clip, 5000.0f);
        CmnSprt_frame_init();
        (*areaMap_JmpTbl[tOrder.sub_mode])();
        Event();
        FS_eventCall();
        animIcon_Calc();
        areaMap_disp();
        GC_frameEnd(pDefaultGC);
    }
    PauseSndBGM();
    Framework_exit(&pDefaultGC->fw);
    FB_destroy(&pDefaultGC->fb);
    nbReadImage_destroy(&stageImage);
    Image_deleteGroup(64);
    if (tTitleSaveGame.bobEvent[areaSel] == 1) {
        Player1SG_destroy();
    }
}

/*
================
BobEvent_Check

Some stages become an event with Bob, the friend, in which the player drives another car, if things went a certain way before (bobEvent: 1 now, 2
over). Later areas end the events of the earlier ones.
================
*/
void BobEvent_Check(void)
{
    StGameTitle_StageStatus *ptStageStatus;

    ptStageStatus = &tTitleSaveGame.stagemap_status[areaSel];
    switch (tTitleSaveGame.select_area) {
    case GT_RESOUTCE_AREA_TRANING:
        break;
    case GT_RESOURCE_AREA_BEGINER:
        if (tTitleSaveGame.bobEvent[1] != 2) {
            if (ptStageStatus->hop_lost_cnt == 2 && stageSel == 1) {
                tTitleSaveGame.bobEvent[1] = 1;
            } else if (ptStageStatus->dance_lost_cnt == 2 && stageSel == 2) {
                tTitleSaveGame.bobEvent[1] = 1;
            }
        }
        break;
    case GT_RESOURCE_AREA_MINOR:
        if (tTitleSaveGame.bobEvent[2] != 2) {
            if (ptStageStatus->hop_clear == 1 && stageSel == 1) {
                tTitleSaveGame.bobEvent[2] = 1;
            } else if (ptStageStatus->dance_clear == 1 && stageSel == 2) {
                tTitleSaveGame.bobEvent[2] = 1;
            }
            tTitleSaveGame.bobEvent[1] = 2;
        }
        break;
    case GT_RESOURCE_AREA_MAJOR:
        if (tTitleSaveGame.bobEvent[3] != 2) {
            if ((ptStageStatus->hop_clear == 1 || ptStageStatus->dance_clear == 1) && stageSel == 0) {
                tTitleSaveGame.bobEvent[3] = 1;
            }
            tTitleSaveGame.bobEvent[1] = 2;
            tTitleSaveGame.bobEvent[2] = 2;
        }
        break;
    case GT_RESOURCE_AREA_SLUM:
        if (tTitleSaveGame.bobEvent[4] != 2) {
            if (ptStageStatus->street_cnt == 2 && stageSel == 0) {
                tTitleSaveGame.bobEvent[4] = 1;
            }
            tTitleSaveGame.bobEvent[1] = 2;
            tTitleSaveGame.bobEvent[2] = 2;
            tTitleSaveGame.bobEvent[3] = 2;
        }
        break;
    case GT_RESOURCE_AREA_RADICAL:
        if (tTitleSaveGame.bobEvent[5] != 2) {
            if ((ptStageStatus->hop_clear == 1 || ptStageStatus->dance_clear == 1) && stageSel == 3) {
                tTitleSaveGame.bobEvent[5] = 1;
            }
            tTitleSaveGame.bobEvent[1] = 2;
            tTitleSaveGame.bobEvent[2] = 2;
            tTitleSaveGame.bobEvent[3] = 2;
            tTitleSaveGame.bobEvent[4] = 2;
        }
        break;
    }
}

/*
================
Permission_Check

Which stages are open (stageMsg_mode: 0 not yet, 1 open, 2 not yet because of the hopping or the dancing). The fourth one needs the area's street,
hopping and dancing won; the street of two areas and a dance need something else.
================
*/
void Permission_Check(void)
{
    int ii;
    StGameTitle_StageStatus *stgmap_sts;
    int streetClear_con;

    stgmap_sts = tTitleSaveGame.stagemap_status;
    for (ii = 0; ii < GT_RESOURCE_AREA_MAX; ii++) {
        if (stgmap_sts[ii].hop_cnt != 0 || stgmap_sts[ii].street_cnt != 0 || stgmap_sts[ii].dance_cnt != 0) {
            tPerm[ii].msg_mode = 1;
        } else {
            tPerm[ii].msg_mode = 0;
        }
        if (stgmap_sts[ii].fst_msg) {
            tPerm[ii].msg_mode = 1;
        }
    }

    tPerm[0].stageMsg_mode[0] = 1;
    tPerm[0].stageMsg_mode[1] = 1;

    tPerm[1].stageMsg_mode[0] = 1;
    tPerm[1].stageMsg_mode[1] = 1;
    tPerm[1].stageMsg_mode[2] = 1;
    tPerm[1].stageMsg_mode[4] = 1;
    streetClear_con = IsAreaClearOnStreet(1);
    if (streetClear_con && stgmap_sts[1].hop_clear == 1 && stgmap_sts[1].dance_clear == 1) {
        tPerm[1].stageMsg_mode[3] = 1;
    } else if (streetClear_con && (stgmap_sts[1].hop_clear == 0 || stgmap_sts[1].dance_clear == 0)) {
        tPerm[1].stageMsg_mode[3] = 2;
    } else {
        tPerm[1].stageMsg_mode[3] = 0;
    }

    tPerm[2].stageMsg_mode[1] = 1;
    tPerm[2].stageMsg_mode[2] = 1;
    tPerm[2].stageMsg_mode[4] = 1;
    if (tTitleSaveGame.radical >= 80) {
        tPerm[2].stageMsg_mode[0] = 1;
    } else {
        tPerm[2].stageMsg_mode[0] = 0;
    }
    streetClear_con = IsAreaClearOnStreet(2);
    if (streetClear_con && stgmap_sts[2].hop_clear == 1 && stgmap_sts[2].dance_clear == 1) {
        tPerm[2].stageMsg_mode[3] = 1;
    } else if (streetClear_con && (stgmap_sts[2].hop_clear == 0 || stgmap_sts[2].dance_clear == 0)) {
        tPerm[2].stageMsg_mode[3] = 2;
    } else {
        tPerm[2].stageMsg_mode[3] = 0;
    }

    tPerm[3].stageMsg_mode[4] = 1;
    tPerm[3].stageMsg_mode[0] = 1;
    streetClear_con = IsArea1stClearOnStreet(3);
    if (streetClear_con) {
        tPerm[3].stageMsg_mode[1] = 1;
        tPerm[3].stageMsg_mode[2] = 1;
    } else {
        tPerm[3].stageMsg_mode[1] = 0;
        tPerm[3].stageMsg_mode[2] = 0;
    }
    streetClear_con = IsAreaClearOnStreet(3);
    if (streetClear_con && stgmap_sts[3].hop_clear == 1 && stgmap_sts[3].dance_clear == 1) {
        tPerm[3].stageMsg_mode[3] = 1;
    } else if (streetClear_con && (stgmap_sts[3].hop_clear == 0 || stgmap_sts[3].dance_clear == 0)) {
        tPerm[3].stageMsg_mode[3] = 2;
    } else {
        tPerm[3].stageMsg_mode[3] = 0;
    }

    tPerm[4].stageMsg_mode[1] = 1;
    tPerm[4].stageMsg_mode[4] = 1;
    streetClear_con = IsArea1stClearOnStreet(4);
    if (streetClear_con) {
        tPerm[4].stageMsg_mode[2] = 1;
    } else {
        tPerm[4].stageMsg_mode[2] = 0;
    }
    if (tTitleSaveGame.radical >= 140) {
        tPerm[4].stageMsg_mode[0] = 1;
    } else {
        tPerm[4].stageMsg_mode[0] = 0;
    }
    streetClear_con = IsAreaClearOnStreet(4);
    if (streetClear_con && stgmap_sts[4].hop_clear == 1 && stgmap_sts[4].dance_clear == 1) {
        tPerm[4].stageMsg_mode[3] = 1;
    } else if (streetClear_con && (stgmap_sts[4].hop_clear == 0 || stgmap_sts[4].dance_clear == 0)) {
        tPerm[4].stageMsg_mode[3] = 2;
    } else {
        tPerm[4].stageMsg_mode[3] = 0;
    }

    tPerm[5].stageMsg_mode[0] = 1;
    tPerm[5].stageMsg_mode[1] = 1;
    tPerm[5].stageMsg_mode[2] = 1;
    tPerm[5].stageMsg_mode[4] = 1;
    streetClear_con = IsAreaClearOnStreet(5);
    if (streetClear_con && stgmap_sts[5].hop_clear == 1 && stgmap_sts[5].dance_clear == 1) {
        tPerm[5].stageMsg_mode[3] = 1;
    } else if (streetClear_con && (stgmap_sts[5].hop_clear == 0 || stgmap_sts[5].dance_clear == 0)) {
        tPerm[5].stageMsg_mode[3] = 2;
    } else {
        tPerm[5].stageMsg_mode[3] = 0;
    }
}

/*
================
getBobFaceID

The friend's face for what he is saying: each pair of lines has one
================
*/
int getBobFaceID(void)
{
    int face_id;

    face_id = 0;
    switch (areaMap_progMsg) {
    case 1:
        if (tPerm[areaSel].msg_mode == 0) {
            face_id = tAreaMap_msg[areaSel].fst_bobFace[msgCnt >> 1];
        }
        break;
    case 2:
        face_id = tAreaMap_msg[areaSel].nxt_bobFace[msgCnt >> 1];
        break;
    case 3:
        face_id = tAreaMap_msg[areaSel].addParts_bobFace[msgCnt >> 1];
        break;
    case 4:
        if (tPerm[areaSel].stageMsg_mode[stageSel] == 1) {
            face_id = tAreaMap_msg[areaSel].tStg_msg[stageSel].cnd_bobFace[msgCnt >> 1];
        } else if (tPerm[areaSel].stageMsg_mode[stageSel] == 0) {
            face_id = tAreaMap_msg[areaSel].tStg_msg[stageSel].nonCnd_bobFace[msgCnt >> 1];
        } else {
            face_id = tAreaMap_msg[areaSel].eventNonCnd_bobFace[msgCnt >> 1];
        }
        break;
    case 5:
        if (tTitleSaveGame.bobEvent[areaSel] == 1) {
            face_id = tAreaMap_msg[areaSel].event_bobFace[msgCnt >> 1];
        } else {
            face_id = tAreaMap_msg[areaSel].tStg_msg[stageSel].sally_bobFace[msgCnt >> 1];
        }
        break;
    case 6:
        face_id = gldEnd_bobFace[msgCnt >> 1];
        break;
    }
    return face_id;
}

/*
================
getAreaMapScrollPos

how far the map is scrolled for an area
================
*/
int getAreaMapScrollPos(int area_nb)
{
    int yy;

    yy = -112;
    if (area_nb != GT_RESOURCE_AREA_MAJOR) {
        yy = -180;
    }
    return yy;
}

/*
================
deb_test

For tests, with the second controller: circle wins the stage that is chosen, L1 the whole area, and another button looks again at what is open.
Nothing calls it.
================
*/
void deb_test(void)
{
    if (trg2 & SCE_PADRright) {
        switch (stageSel) {
        case 0:
            tTitleSaveGame.stagemap_status[areaSel].street_clear = 1;
            tTitleSaveGame.fan += 300;
            tTitleSaveGame.radical += 10;
            break;
        case 1:
            tTitleSaveGame.stagemap_status[areaSel].hop_clear = 1;
            break;
        case 2:
            tTitleSaveGame.stagemap_status[areaSel].dance_clear = 1;
            break;
        case 3:
            tTitleSaveGame.stagemap_status[areaSel].event_clear = 1;
            tTitleSaveGame.stagemap_status[areaSel].all_clear = 1;
            break;
        case 4:
            break;
        }
    }
    if (trg2 & SCE_PADL1) {
        tTitleSaveGame.stagemap_status[areaSel].all_clear = 1;
    }
    if (trg2 & 0x400) {
        Permission_Check();
        max_area_num = getMaxAreaSel();
    }
}

/*
================
goldenClear_stagePlaceIn

areaMap_stagePlaceIn() after the last victory: it waits for the picture and goes on to the speech
================
*/
void goldenClear_stagePlaceIn(void)
{
    int xx;
    int yy;    // our name
    int ii;

    switch (place_mode) {
    case 0:
        if (stageImage.progress != 3) {
            break;
        }
        xx = tAreaMap_pos.xx + tAreaIcon_pos[areaSel].xx;
        yy = tAreaMap_pos.yy + tAreaIcon_pos[areaSel].yy / 2;
        stageMap_rag = atan2(yy, xx);
        stageMap_leng = sqrt(pow(xx, 2.0) + pow(yy, 2.0));
        areaMap_progMsg = 0;
        for (ii = 0; ii < max_stage_num; ii++) {
            tStage_pos[areaSel][ii].ww = 0;
            tStage_pos[areaSel][ii].hh = 0;
        }
        for (ii = 0; ii < 2; ii++) {
            tTrayning_pos[ii].ww = 0;
            tTrayning_pos[ii].hh = 0;
        }
        tClearCup_pos.ww = 0;
        tClearCup_pos.hh = 0;
        leng_dec = stageMap_leng / 10;
        ww_dec = 36;
        hh_dec = 20;
        isStageDisp = 1;
        tStageMap_pos.ww = 0;
        tStageMap_pos.hh = 0;
        place_mode++;
        // fall through
    case 1:
        stageMap_leng -= leng_dec;
        if (stageMap_leng < 0) {
            stageMap_leng = 0;
        }
        tStageMap_pos.xx = stageMap_leng * cosf(stageMap_rag);
        tStageMap_pos.yy = stageMap_leng * sinf(stageMap_rag);
        areaMap_fade -= 10;
        if (areaMap_fade < 64) {
            areaMap_fade = 64;
        }
        tStageMap_pos.ww += ww_dec;
        if (tStageMap_pos.ww > 367) {
            tStageMap_pos.ww = 367;
        }
        tStageMap_pos.hh += hh_dec;
        if (tStageMap_pos.hh > 207) {
            tStageMap_pos.hh = 207;
        }
        if (tStageMap_pos.ww == 367 && tStageMap_pos.hh == 207 && tStageMap_pos.xx == 0 && tStageMap_pos.yy == 0) {
            place_mode++;
        }
        break;
    case 2:
        for (ii = 0; ii < max_stage_num; ii++) {
            tStage_pos[areaSel][ii].ww += 10;
            tStage_pos[areaSel][ii].hh += 10;
            if (tStage_pos[areaSel][ii].ww > 100) {
                tStage_pos[areaSel][ii].ww = 100;
            }
            if (tStage_pos[areaSel][ii].hh > 92) {
                tStage_pos[areaSel][ii].hh = 92;
            }
        }
        tClearCup_pos.ww += 6;
        if (tClearCup_pos.ww > 48) {
            tClearCup_pos.ww = 48;
        }
        tClearCup_pos.hh += 6;
        if (tClearCup_pos.hh > 52) {
            tClearCup_pos.hh = 52;
        }
        if (tStage_pos[areaSel][0].ww == 100 && tStage_pos[areaSel][0].hh == 92) {
            place_mode = 0;
            tOrder.sub_mode = kGoldenClear_msg;
            areaMap_progMsg = 6;
        }
        break;
    }
}

/*
================
areamap_GoldenClearMsg

the friend's speech after the last victory
================
*/
void areamap_GoldenClearMsg(void)
{
    if (enter_wait(220, 95, trg1)) {
        if (isMsgLoop) {
            msgCnt += 2;
        } else {
            isMsgLoop = 0;
            Fade_ReqFadeOut(1, 1);
            tOrder.sub_mode = kGolden_fadeOut_wait;
        }
    }
}

/*
================
areamap_GoldenClearFade_wait

Waits until the screen is dark, then the ending begins
================
*/
void areamap_GoldenClearFade_wait(void)
{
    if (tSysFade.IsBlackFading != 1) {
        tOrder.main_mode = kMD_GOLDEN_ENDING;
    }
}
