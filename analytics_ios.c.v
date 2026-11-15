module analytics

$if ios {
	#flag -framework Foundation
	#flag -I @DIR
	#include "@DIR/analytics_ios.h"

	fn C.velo_ios_http_post(&char, &char, &char) int
	fn C.velo_ios_http_post_async(&char, &char, &char)

	fn send_ios_http_post(url string, api_key string, json_body string) bool {
		res := C.velo_ios_http_post(&char(url.str), &char(api_key.str), &char(json_body.str))
		return res == 1
	}

	fn send_ios_http_post_async(url string, api_key string, json_body string) {
		C.velo_ios_http_post_async(&char(url.str), &char(api_key.str), &char(json_body.str))
	}
} $else {
	fn send_ios_http_post(url string, api_key string, json_body string) bool {
		return false
	}

	fn send_ios_http_post_async(url string, api_key string, json_body string) {}
}
